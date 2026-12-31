#!/usr/bin/python3 -i
#
# Copyright (c) 2018 Valve Corporation
# Copyright (c) 2018-2025 LunarG, Inc.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to
# deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
# sell copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
# FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
# IN THE SOFTWARE.

import sys
from khronos_base_generator import write

class KhronosFrameLoopConsumerBaseHeaderGenerator():
    """KhronosFrameLoopConsumerBaseHeaderGenerator
    Generates C++ header for the generated frame loop functions.
    """

    def skip_generating_command(self, command):
        return (command not in
                (self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_HANDLE_OVERRIDES +
                 self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_HANDLES_OVERRIDES +
                 self.REPLAY_FRAME_LOOP_RESOURCE_FREE_SINGLE_HANDLE_OVERRIDES +
                 self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_BIND_MEMORY +
                 self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_BIND_MEMORY +
                 self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_NOT_FULLY_IMPLEMENTED +
                 self.REPLAY_FRAME_LOOP_RESOURCE_FREE_NOT_FULLY_IMPLEMENTED))

    def write_class_setup(self, class_name, constructor_args):
        write(
            'class {class_name} : public VulkanReplayConsumer'.format(
                class_name=class_name
            ),
            file=self.outFile
        )
        write('{', file=self.outFile)
        write('  public:', file=self.outFile)
        if constructor_args:
            arg_list = ', '.join(
                [arg.split(' ')[-1] for arg in constructor_args.split(',')]
            )
            write(
                '    {class_name}({}, graphics::FrameLoopInfo& frame_loop_info) :\n        VulkanReplayConsumer({}), lifetime_tracker_(frame_loop_info)'.format(
                    constructor_args, arg_list, class_name=class_name
                ),
                file=self.outFile
            )
            write('    {}\n', file=self.outFile)
        else:
            write('    {}() {{ }}\n'.format(class_name), file=self.outFile)
        write('    virtual ~{}() override {{ }}'.format(class_name), file=self.outFile)
        write('    virtual graphics::FrameLoopInfo& getFrameLoopInfo() = 0;', file=self.outFile)

    def write_class_completion(self):
        write('', file=self.outFile)
        write('    protected:', file=self.outFile)
        write('        /// Tracks a call creating a single object. Returns whether the call has to be replayed.', file=self.outFile)
        write('        template <typename T>', file=self.outFile)
        write('        bool OnCreate(const HandlePointerDecoder<T>& object)', file=self.outFile)
        write('        {', file=self.outFile)
        write('            return !object.IsNull() && !lifetime_tracker_.OnAllocate(object.GetSpan()).IsSkipped();', file=self.outFile)
        write('        }\n', file=self.outFile)
        write('        /// Tracks a call destroying a single object. Returns whether the call has to be replayed.', file=self.outFile)
        write('        bool OnDestroy(format::HandleId handle)', file=self.outFile)
        write('        {', file=self.outFile)
        write('            if (lifetime_tracker_.OnFree({ &handle, 1 }).IsSkipped())', file=self.outFile)
        write('            {', file=self.outFile)
        write('                return false;', file=self.outFile)
        write('            }\n', file=self.outFile)
        write('            // An object created again by the next iteration has to be bound to its memory again.', file=self.outFile)
        write('            boundMemory.erase(handle);', file=self.outFile)
        write('            return true;', file=self.outFile)
        write('        }\n', file=self.outFile)
        write('        /// Decides which creates and destroys each iteration replays.', file=self.outFile)
        write('        /// Capture IDs are unique across object types, so they can share a tracker.', file=self.outFile)
        write('        FrameLoopLifetimeTracker                               lifetime_tracker_;', file=self.outFile)
        write('        std::unordered_map<format::HandleId, format::HandleId> boundMemory;', file=self.outFile)
        write('};', file=self.outFile)

    def write_class_contents(self):
        for cmd in self.get_all_filtered_cmd_names():

            if self.skip_generating_command(cmd):
                continue

            info = self.all_cmd_params[cmd]
            return_type = info[0]
            values = info[2]

            decl = self.make_consumer_func_decl(
                return_type, 'Process_' + cmd, values
            )
            cmddef = '\n'
            cmddef += self.indent(
                decl + ' override;', self.INDENT_SIZE
            )
            write(cmddef, file=self.outFile)

    def output_header_contents(self, class_name, constructor_args):
        self.write_class_setup(class_name, constructor_args)
        self.write_class_contents()
        self.write_class_completion()
