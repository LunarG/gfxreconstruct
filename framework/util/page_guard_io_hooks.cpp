/*
** Copyright (c) 2026 Samsung
**
** Permission is hereby granted, free of charge, to any person obtaining a
** copy of this software and associated documentation files (the "Software"),
** to deal in the Software without restriction, including without limitation
** the rights to use, copy, modify, merge, publish, distribute, sublicense,
** and/or sell copies of the Software, and to permit persons to whom the
** Software is furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
** DEALINGS IN THE SOFTWARE.
*/

#include "util/page_guard_io_hooks.h"

#if defined(__linux__) && (defined(__aarch64__) || defined(__x86_64__))

#include "util/logging.h"
#include "util/page_guard_manager.h"

#include <dlfcn.h>
#include <elf.h>
#include <errno.h>
#include <link.h>
#include <string.h>
#include <sys/mman.h>
#include <sched.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(util)

#if defined(__aarch64__)
static constexpr uint32_t kJumpSlotReloc = R_AARCH64_JUMP_SLOT;
static constexpr uint32_t kGlobDatReloc  = R_AARCH64_GLOB_DAT;
#else
static constexpr uint32_t kJumpSlotReloc = R_X86_64_JUMP_SLOT;
static constexpr uint32_t kGlobDatReloc  = R_X86_64_GLOB_DAT;
#endif

// Consecutive EFAULT results with no progress before a read gives up.
static constexpr uint32_t kMaxUnguardRetries = 8;

// Bounds how far ahead of a read the guard is removed.
static constexpr size_t kUnguardChunkSize = 4 * 1024 * 1024;

#if defined(__ANDROID__)
static constexpr const char* kLibcName = "libc.so";
#else
static constexpr const char* kLibcName = "libc.so.6";
#endif

using PreadFunc  = ssize_t (*)(int, void*, size_t, off64_t);
using ReadFunc   = ssize_t (*)(int, void*, size_t);
using ReadvFunc  = ssize_t (*)(int, const struct iovec*, int);
using PreadvFunc = ssize_t (*)(int, const struct iovec*, int, off64_t);

// FORTIFY variants that compilers substitute when the buffer size is known.
using PreadChkFunc = ssize_t (*)(int, void*, size_t, off64_t, size_t);
using ReadChkFunc  = ssize_t (*)(int, void*, size_t, size_t);

static PreadFunc    s_real_pread64     = nullptr;
static PreadFunc    s_real_pread       = nullptr;
static ReadFunc     s_real_read        = nullptr;
static PreadChkFunc s_real_pread64_chk = nullptr;
static PreadChkFunc s_real_pread_chk   = nullptr;
static ReadChkFunc  s_real_read_chk    = nullptr;
static ReadvFunc    s_real_readv       = nullptr;
static PreadvFunc   s_real_preadv      = nullptr;

static std::mutex         s_hook_lock;
static size_t             s_patched_slots = 0;
static size_t             s_failed_slots  = 0;
static bool               s_installed     = false;
static uintptr_t          s_self_base     = 0;
static unsigned long long s_load_events   = 0;

// Lets RemovePageGuardIoHooks wait for in-flight calls into the page guard manager before it is destroyed.
static std::atomic<bool>     s_enabled{ false };
static std::atomic<uint32_t> s_unguard_calls{ 0 };

static uintptr_t PageSize()
{
    static const uintptr_t page_size = static_cast<uintptr_t>(sysconf(_SC_PAGESIZE));
    return page_size;
}

// Same effect as a write fault on each tracked page in the first chunk of the range.
// Returns whether the first page is tracked, which is where a failed read stopped.
static bool UnguardRange(void* address, size_t size)
{
    s_unguard_calls.fetch_add(1);

    PageGuardManager* manager = s_enabled.load() ? PageGuardManager::Get() : nullptr;
    bool              found   = false;

    size = std::min(size, kUnguardChunkSize);
    if ((manager != nullptr) && (size != 0) && manager->MayContainTrackedMemory(address, size))
    {
        const uintptr_t start = reinterpret_cast<uintptr_t>(address);
        const uintptr_t end   = start + size;

        found = manager->HandleGuardPageViolation(address, true, true);
        for (uintptr_t page = (start & ~(PageSize() - 1)) + PageSize(); page < end; page += PageSize())
        {
            manager->HandleGuardPageViolation(reinterpret_cast<void*>(page), true, true);
        }
    }

    s_unguard_calls.fetch_sub(1);
    return found;
}

static bool IsRegularFile(int fd)
{
    struct stat file_stat = {};
    return (fstat(fd, &file_stat) == 0) && S_ISREG(file_stat.st_mode);
}

template <typename ReadOp>
static ssize_t ReadWithUnguard(int fd, void* buffer, size_t count, ReadOp read_op)
{
    uint8_t* bytes   = static_cast<uint8_t*>(buffer);
    size_t   done    = 0;
    uint32_t retries = 0;

    while (true)
    {
        ssize_t result = read_op(bytes + done, count - done, done);
        if (result < 0)
        {
            if ((errno == EFAULT) && (retries++ < kMaxUnguardRetries) && UnguardRange(bytes + done, count - done))
            {
                continue;
            }
            return (done > 0) ? static_cast<ssize_t>(done) : result;
        }

        done += static_cast<size_t>(result);
        retries = 0;

        // A short read from a regular file may mean the kernel stopped at a guarded page.
        if ((result == 0) || (done == count) || !IsRegularFile(fd) || !UnguardRange(bytes + done, count - done))
        {
            return static_cast<ssize_t>(done);
        }
    }
}

static ssize_t HookPread64(int fd, void* buffer, size_t count, off64_t offset)
{
    return ReadWithUnguard(fd, buffer, count, [&](void* dst, size_t size, size_t done) {
        return s_real_pread64(fd, dst, size, offset + static_cast<off64_t>(done));
    });
}

static ssize_t HookPread(int fd, void* buffer, size_t count, off64_t offset)
{
    return ReadWithUnguard(fd, buffer, count, [&](void* dst, size_t size, size_t done) {
        return s_real_pread(fd, dst, size, offset + static_cast<off64_t>(done));
    });
}

static ssize_t HookRead(int fd, void* buffer, size_t count)
{
    return ReadWithUnguard(
        fd, buffer, count, [&](void* dst, size_t size, size_t) { return s_real_read(fd, dst, size); });
}

static ssize_t HookPread64Chk(int fd, void* buffer, size_t count, off64_t offset, size_t buffer_size)
{
    return ReadWithUnguard(fd, buffer, count, [&](void* dst, size_t size, size_t done) {
        return s_real_pread64_chk(fd, dst, size, offset + static_cast<off64_t>(done), buffer_size - done);
    });
}

static ssize_t HookPreadChk(int fd, void* buffer, size_t count, off64_t offset, size_t buffer_size)
{
    return ReadWithUnguard(fd, buffer, count, [&](void* dst, size_t size, size_t done) {
        return s_real_pread_chk(fd, dst, size, offset + static_cast<off64_t>(done), buffer_size - done);
    });
}

static ssize_t HookReadChk(int fd, void* buffer, size_t count, size_t buffer_size)
{
    return ReadWithUnguard(fd, buffer, count, [&](void* dst, size_t size, size_t done) {
        return s_real_read_chk(fd, dst, size, buffer_size - done);
    });
}

// Later buffers are unguarded as the read reaches them.
static bool UnguardFirstBuffer(const struct iovec* iov, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (iov[i].iov_len != 0)
        {
            return UnguardRange(iov[i].iov_base, iov[i].iov_len);
        }
    }
    return false;
}

template <typename ReadOp>
static ssize_t ReadVectorWithUnguard(int fd, const struct iovec* iov, int count, ReadOp read_op)
{
    std::vector<struct iovec> rest;
    const struct iovec*       current       = iov;
    int                       current_count = count;
    int                       first         = 0;
    size_t                    offset        = 0;
    size_t                    done          = 0;
    uint32_t                  retries       = 0;

    while (true)
    {
        ssize_t result = read_op(current, current_count, done);
        if (result < 0)
        {
            if ((errno == EFAULT) && (retries++ < kMaxUnguardRetries) && UnguardFirstBuffer(current, current_count))
            {
                continue;
            }
            return (done > 0) ? static_cast<ssize_t>(done) : result;
        }

        done += static_cast<size_t>(result);

        // Find the buffer and offset where the read stopped.
        size_t skip = static_cast<size_t>(result);
        while ((first < count) && (skip >= iov[first].iov_len - offset))
        {
            skip -= iov[first].iov_len - offset;
            offset = 0;
            ++first;
        }
        offset += skip;
        retries = 0;

        if ((result == 0) || (first == count))
        {
            return static_cast<ssize_t>(done);
        }

        // A short read from a regular file may mean the kernel stopped at a guarded page.
        uint8_t* stop = static_cast<uint8_t*>(iov[first].iov_base) + offset;
        if (!IsRegularFile(fd) || !UnguardRange(stop, iov[first].iov_len - offset))
        {
            return static_cast<ssize_t>(done);
        }

        rest.assign(iov + first, iov + count);
        rest[0].iov_base = stop;
        rest[0].iov_len -= offset;
        current       = rest.data();
        current_count = static_cast<int>(rest.size());
    }
}

static ssize_t HookReadv(int fd, const struct iovec* iov, int count)
{
    return ReadVectorWithUnguard(
        fd, iov, count, [&](const struct iovec* buffers, int size, size_t) { return s_real_readv(fd, buffers, size); });
}

// On 64-bit targets preadv and preadv64 are the same function.
static ssize_t HookPreadv(int fd, const struct iovec* iov, int count, off64_t offset)
{
    return ReadVectorWithUnguard(fd, iov, count, [&](const struct iovec* buffers, int size, size_t done) {
        return s_real_preadv(fd, buffers, size, offset + static_cast<off64_t>(done));
    });
}

struct HookTarget
{
    const char* name;
    void*       hook;
};

static const HookTarget kHookTargets[] = {
    { "pread64", reinterpret_cast<void*>(HookPread64) },
    { "pread", reinterpret_cast<void*>(HookPread) },
    { "read", reinterpret_cast<void*>(HookRead) },
    { "__pread64_chk", reinterpret_cast<void*>(HookPread64Chk) },
    { "__pread_chk", reinterpret_cast<void*>(HookPreadChk) },
    { "__read_chk", reinterpret_cast<void*>(HookReadChk) },
    { "readv", reinterpret_cast<void*>(HookReadv) },
    { "preadv", reinterpret_cast<void*>(HookPreadv) },
    { "preadv64", reinterpret_cast<void*>(HookPreadv) },
};

static bool WriteSlot(void** slot, void* value, bool relro)
{
    void* page = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(slot) & ~(PageSize() - 1));
    if (mprotect(page, PageSize(), PROT_READ | PROT_WRITE) != 0)
    {
        return false;
    }

    __atomic_store_n(slot, value, __ATOMIC_RELEASE);

    if (relro)
    {
        mprotect(page, PageSize(), PROT_READ);
    }
    return true;
}

static int ReadLoadEvents(struct dl_phdr_info* info, size_t size, void* data)
{
    auto events = static_cast<unsigned long long*>(data);
    if (size >= offsetof(struct dl_phdr_info, dlpi_adds) + sizeof(info->dlpi_adds))
    {
        *events = info->dlpi_adds;
        return 1;
    }

    // Before API 30 the object count is the best available change signal.
    ++(*events);
    return 0;
}

static unsigned long long LoadEvents()
{
    unsigned long long events = 0;
    dl_iterate_phdr(ReadLoadEvents, &events);
    return events;
}

static bool SkipObject(const char* path, uintptr_t base, uintptr_t self_base)
{
    if ((path == nullptr) || (base == self_base))
    {
        return true;
    }

    // The main program has an empty name on glibc and is patched like any library.
    const char* slash = strrchr(path, '/');
    const char* name  = (slash != nullptr) ? slash + 1 : path;
    return (strncmp(name, "libc.so", 7) == 0) || (strncmp(name, "libdl.so", 8) == 0) ||
           (strncmp(name, "linker", 6) == 0) || (strncmp(name, "ld-", 3) == 0);
}

// glibc relocates d_ptr values in place; bionic and musl leave them as offsets from the load bias.
static uintptr_t DynamicAddress(uintptr_t bias, ElfW(Addr) value)
{
    return (value >= bias) ? static_cast<uintptr_t>(value) : bias + static_cast<uintptr_t>(value);
}

static int PatchObject(struct dl_phdr_info* info, size_t, void*)
{
    const uintptr_t bias = static_cast<uintptr_t>(info->dlpi_addr);

    if (SkipObject(info->dlpi_name, bias, s_self_base))
    {
        return 0;
    }

    const ElfW(Phdr)* dynamic_phdr = nullptr;
    const ElfW(Phdr)* relro_phdr   = nullptr;
    for (ElfW(Half) i = 0; i < info->dlpi_phnum; ++i)
    {
        if (info->dlpi_phdr[i].p_type == PT_DYNAMIC)
        {
            dynamic_phdr = &info->dlpi_phdr[i];
        }
        else if (info->dlpi_phdr[i].p_type == PT_GNU_RELRO)
        {
            relro_phdr = &info->dlpi_phdr[i];
        }
    }

    if (dynamic_phdr == nullptr)
    {
        return 0;
    }

    const ElfW(Sym)* symtab  = nullptr;
    const char* strtab       = nullptr;
    const ElfW(Rela)* jmprel = nullptr;
    size_t jmprel_size       = 0;
    const ElfW(Rela)* rela   = nullptr;
    size_t rela_size         = 0;

    for (auto dyn = reinterpret_cast<const ElfW(Dyn)*>(bias + dynamic_phdr->p_vaddr); dyn->d_tag != DT_NULL; ++dyn)
    {
        switch (dyn->d_tag)
        {
            case DT_SYMTAB:
                symtab = reinterpret_cast<const ElfW(Sym)*>(DynamicAddress(bias, dyn->d_un.d_ptr));
                break;
            case DT_STRTAB:
                strtab = reinterpret_cast<const char*>(DynamicAddress(bias, dyn->d_un.d_ptr));
                break;
            case DT_JMPREL:
                jmprel = reinterpret_cast<const ElfW(Rela)*>(DynamicAddress(bias, dyn->d_un.d_ptr));
                break;
            case DT_PLTRELSZ:
                jmprel_size = dyn->d_un.d_val;
                break;
            case DT_RELA:
                rela = reinterpret_cast<const ElfW(Rela)*>(DynamicAddress(bias, dyn->d_un.d_ptr));
                break;
            case DT_RELASZ:
                rela_size = dyn->d_un.d_val;
                break;
            default:
                break;
        }
    }

    if ((symtab == nullptr) || (strtab == nullptr))
    {
        return 0;
    }

    uintptr_t relro_start = 0;
    uintptr_t relro_end   = 0;
    if (relro_phdr != nullptr)
    {
        relro_start = (bias + relro_phdr->p_vaddr) & ~(PageSize() - 1);
        relro_end   = (bias + relro_phdr->p_vaddr + relro_phdr->p_memsz) & ~(PageSize() - 1);
    }

    auto patch_relocs = [&](const ElfW(Rela) * relocs, size_t size) {
        if (relocs == nullptr)
        {
            return;
        }

        for (size_t i = 0; i < size / sizeof(ElfW(Rela)); ++i)
        {
            const uint32_t type = static_cast<uint32_t>(ELF64_R_TYPE(relocs[i].r_info));
            if ((type != kJumpSlotReloc) && (type != kGlobDatReloc))
            {
                continue;
            }

            const char* name = strtab + symtab[ELF64_R_SYM(relocs[i].r_info)].st_name;
            for (const HookTarget& target : kHookTargets)
            {
                if (strcmp(name, target.name) != 0)
                {
                    continue;
                }

                void**          slot    = reinterpret_cast<void**>(bias + relocs[i].r_offset);
                const uintptr_t address = reinterpret_cast<uintptr_t>(slot);
                const bool      relro   = (address >= relro_start) && (address < relro_end);

                if (*slot != target.hook)
                {
                    ++(WriteSlot(slot, target.hook, relro) ? s_patched_slots : s_failed_slots);
                }
                break;
            }
        }
    };

    patch_relocs(jmprel, jmprel_size);
    patch_relocs(rela, rela_size);

    return 0;
}

void InstallPageGuardIoHooks()
{
    std::lock_guard<std::mutex> lock(s_hook_lock);

    if (s_installed)
    {
        s_enabled.store(true);
        return;
    }

    void* libc = dlopen(kLibcName, RTLD_NOW | RTLD_NOLOAD);
    if (libc == nullptr)
    {
        GFXRECON_LOG_WARNING("Page guard IO hooks not installed: %s not found", kLibcName);
        return;
    }

    s_real_pread64     = reinterpret_cast<PreadFunc>(dlsym(libc, "pread64"));
    s_real_pread       = reinterpret_cast<PreadFunc>(dlsym(libc, "pread"));
    s_real_read        = reinterpret_cast<ReadFunc>(dlsym(libc, "read"));
    s_real_pread64_chk = reinterpret_cast<PreadChkFunc>(dlsym(libc, "__pread64_chk"));
    s_real_pread_chk   = reinterpret_cast<PreadChkFunc>(dlsym(libc, "__pread_chk"));
    s_real_read_chk    = reinterpret_cast<ReadChkFunc>(dlsym(libc, "__read_chk"));
    s_real_readv       = reinterpret_cast<ReadvFunc>(dlsym(libc, "readv"));
    s_real_preadv      = reinterpret_cast<PreadvFunc>(dlsym(libc, "preadv"));
    dlclose(libc);

    Dl_info self_info = {};
    if ((s_real_pread64 == nullptr) || (s_real_pread == nullptr) || (s_real_read == nullptr) ||
        (s_real_pread64_chk == nullptr) || (s_real_pread_chk == nullptr) || (s_real_read_chk == nullptr) ||
        (s_real_readv == nullptr) || (s_real_preadv == nullptr) ||
        (dladdr(reinterpret_cast<void*>(InstallPageGuardIoHooks), &self_info) == 0))
    {
        GFXRECON_LOG_WARNING("Page guard IO hooks not installed: symbol lookup failed");
        return;
    }

    // Patched slots are never restored, so this library must stay loaded.
    if (dlopen(self_info.dli_fname, RTLD_NOW | RTLD_NODELETE) == nullptr)
    {
        GFXRECON_LOG_WARNING("Page guard IO hooks not installed: could not pin %s", self_info.dli_fname);
        return;
    }

    s_self_base   = reinterpret_cast<uintptr_t>(self_info.dli_fbase);
    s_load_events = LoadEvents();
    dl_iterate_phdr(PatchObject, nullptr);

    s_installed = true;
    s_enabled.store(true);
    GFXRECON_LOG_INFO(
        "Page guard IO hooks installed in %zu import slots (%zu failed)", s_patched_slots, s_failed_slots);
}

void RefreshPageGuardIoHooks()
{
    std::lock_guard<std::mutex> lock(s_hook_lock);

    if (!s_installed)
    {
        return;
    }

    const unsigned long long events = LoadEvents();
    if (events == s_load_events)
    {
        return;
    }

    const size_t previous = s_patched_slots + s_failed_slots;
    s_load_events         = events;
    dl_iterate_phdr(PatchObject, nullptr);

    if ((s_patched_slots + s_failed_slots) != previous)
    {
        GFXRECON_LOG_INFO(
            "Page guard IO hooks installed in %zu import slots (%zu failed)", s_patched_slots, s_failed_slots);
    }
}

// Slots stay patched because their libraries may be gone; a disabled hook only forwards to libc.
void RemovePageGuardIoHooks()
{
    std::lock_guard<std::mutex> lock(s_hook_lock);

    s_enabled.store(false);
    while (s_unguard_calls.load() != 0)
    {
        sched_yield();
    }
}

GFXRECON_END_NAMESPACE(util)
GFXRECON_END_NAMESPACE(gfxrecon)

#else

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(util)

void InstallPageGuardIoHooks() {}

void RefreshPageGuardIoHooks() {}

void RemovePageGuardIoHooks() {}

GFXRECON_END_NAMESPACE(util)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif
