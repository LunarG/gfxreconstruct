/*
** Copyright (c) 2026 LunarG, Inc.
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

#include <catch2/catch.hpp>
#include "util/threadpool.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <future>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

using gfxrecon::util::ThreadPool;

TEST_CASE("threadpool - join_all drains queued tasks and is idempotent", "[]")
{
    constexpr size_t kNumWorkers = 2;
    constexpr size_t kNumTasks   = 32;

    std::mutex              start_mutex;
    std::condition_variable start_cv;
    size_t                  started = 0;
    std::atomic<size_t>     completed{ 0 };

    // Declare pool after captured state so ~ThreadPool() drains workers before those locals are destroyed.
    ThreadPool pool(kNumWorkers);

    // Keep gate_promise after pool so unwinding before set_value() abandons the
    // promise and unblocks gate.wait() before ~ThreadPool() joins the workers.
    std::promise<void>       gate_promise;
    std::shared_future<void> gate = gate_promise.get_future().share();

    std::vector<std::future<void>> blocker_futures;
    blocker_futures.reserve(kNumWorkers);
    for (size_t i = 0; i < kNumWorkers; ++i)
    {
        blocker_futures.push_back(pool.post([&start_mutex, &start_cv, &started, gate]() {
            {
                std::lock_guard<std::mutex> lock(start_mutex);
                ++started;
            }
            start_cv.notify_one();
            gate.wait();
        }));
    }

    {
        std::unique_lock<std::mutex> lock(start_mutex);
        start_cv.wait(lock, [&started]() { return started == kNumWorkers; });
    }

    std::vector<std::future<size_t>> futures;
    futures.reserve(kNumTasks);
    for (size_t i = 0; i < kNumTasks; ++i)
    {
        auto work = [i, &completed]() {
            completed.fetch_add(1, std::memory_order_relaxed);
            return i * 2;
        };
        if (i % 2 == 0)
        {
            futures.push_back(pool.post<ThreadPool::Priority::High>(work));
        }
        else
        {
            futures.push_back(pool.post<ThreadPool::Priority::Default>(work));
        }
    }

    // All workers are still blocked on the gate, so every queued task is unstarted.
    REQUIRE(completed.load(std::memory_order_relaxed) == 0);

    std::thread releaser([&gate_promise]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        gate_promise.set_value();
    });

    pool.join_all();
    releaser.join();

    REQUIRE(pool.numthreads() == 0);
    REQUIRE(completed.load(std::memory_order_relaxed) == kNumTasks);
    for (auto& f : blocker_futures)
    {
        REQUIRE_NOTHROW(f.get());
    }
    for (size_t i = 0; i < kNumTasks; ++i)
    {
        REQUIRE(futures[i].get() == i * 2);
    }

    // Calling join_all() again after draining is a safe no-op.
    pool.join_all();
    REQUIRE(pool.numthreads() == 0);
    REQUIRE(pool.poll() == 0);

    // Verify the pool transitioned to 0-thread mode (poll executes, join_all clears).
    auto post_after_join = pool.post([]() { return 123; });
    REQUIRE(pool.poll() == 1);
    REQUIRE(post_after_join.get() == 123);

    auto dropped_after_join = pool.post([]() { return 456; });
    pool.join_all();
    REQUIRE(pool.poll() == 0);
    REQUIRE_THROWS_AS(dropped_after_join.get(), std::future_error);
}

TEST_CASE("threadpool - destructor drains queued tasks", "[]")
{
    constexpr size_t                 kNumTasks = 16;
    std::atomic<size_t>              completed{ 0 };
    std::future<void>                blocker;
    std::vector<std::future<size_t>> futures;
    futures.reserve(kNumTasks);

    std::thread releaser;
    {
        std::promise<void> started;
        auto               started_future = started.get_future();
        ThreadPool         pool(1);

        // Keep gate_promise after pool so unwinding before releaser starts
        // abandons the promise and unblocks gate.wait() before ~ThreadPool().
        std::promise<void>       gate_promise;
        std::shared_future<void> gate = gate_promise.get_future().share();

        blocker = pool.post([&started, gate]() {
            started.set_value();
            gate.wait();
        });
        started_future.wait();

        for (size_t i = 0; i < kNumTasks; ++i)
        {
            auto work = [i, &completed]() {
                completed.fetch_add(1, std::memory_order_relaxed);
                return i + 1;
            };
            if (i % 2 == 0)
            {
                futures.push_back(pool.post<ThreadPool::Priority::High>(work));
            }
            else
            {
                futures.push_back(pool.post<ThreadPool::Priority::Default>(work));
            }
        }

        REQUIRE(completed.load(std::memory_order_relaxed) == 0);

        releaser = std::thread([promise = std::move(gate_promise)]() mutable {
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
            promise.set_value();
        });
    }

    releaser.join();
    REQUIRE_NOTHROW(blocker.get());
    REQUIRE(completed.load(std::memory_order_relaxed) == kNumTasks);
    for (size_t i = 0; i < kNumTasks; ++i)
    {
        REQUIRE(futures[i].get() == i + 1);
    }
}

TEST_CASE("threadpool - empty pool poll and join_all", "[]")
{
    ThreadPool pool;
    REQUIRE(pool.numthreads() == 0);

    auto polled = pool.post([]() { return 7; });
    REQUIRE(pool.poll() == 1);
    REQUIRE(polled.get() == 7);

    auto cleared_high    = pool.post<ThreadPool::Priority::High>([]() { return 42; });
    auto cleared_default = pool.post([]() { return 99; });
    pool.join_all();
    REQUIRE(pool.poll() == 0);
    REQUIRE_THROWS_AS(cleared_high.get(), std::future_error);
    REQUIRE_THROWS_AS(cleared_default.get(), std::future_error);

    // Repeated join_all() on an empty pool remains safe.
    pool.join_all();
    REQUIRE(pool.numthreads() == 0);
}

TEST_CASE("threadpool - set_num_threads drains queued tasks", "[]")
{
    std::promise<void> started;
    auto               started_future = started.get_future();

    ThreadPool pool(1);

    std::promise<void>       gate_promise;
    std::shared_future<void> gate = gate_promise.get_future().share();

    auto blocker = pool.post([&started, gate]() {
        started.set_value();
        gate.wait();
    });
    started_future.wait();

    auto queued = pool.post([]() { return 7; });

    struct ThreadJoiner
    {
        std::thread thread;
        ~ThreadJoiner()
        {
            if (thread.joinable())
            {
                thread.join();
            }
        }
    } releaser{ std::thread([&gate_promise]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        gate_promise.set_value();
    }) };

    pool.set_num_threads(2);
    releaser.thread.join();

    REQUIRE_NOTHROW(blocker.get());
    REQUIRE(queued.get() == 7);
    REQUIRE(pool.numthreads() == 2);

    auto after_resize = pool.post([]() { return 11; });
    REQUIRE(after_resize.get() == 11);
}
