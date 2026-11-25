#!/usr/bin/python3 -i
#
# Copyright (c) 2026 LunarG, Inc.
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

"""Generates the Vulkan stage command buffer header."""

import sys

from vulkan_base_generator import write
from vulkan_consumer_stage_header_generator import VulkanConsumerStageHeaderGenerator


class VulkanStageCommandBufferHeaderGenerator(VulkanConsumerStageHeaderGenerator):
    """Generates the Vulkan stage command buffer header."""

    # vk.xml marks these commands as actions inside a render pass, like the draws. They end the instance,
    # move to the next subpass, clear attachments or begin a custom resolve, so none of them is a draw.
    NOT_DRAW_CMD_NAMES = {
        'vkCmdBeginCustomResolveEXT',
        'vkCmdClearAttachments',
        'vkCmdEndRenderPass',
        'vkCmdEndRenderPass2',
        'vkCmdEndRenderPass2KHR',
        'vkCmdEndRendering',
        'vkCmdEndRendering2EXT',
        'vkCmdEndRendering2KHR',
        'vkCmdEndRenderingKHR',
        'vkCmdNextSubpass',
        'vkCmdNextSubpass2',
        'vkCmdNextSubpass2KHR',
    }

    # vk.xml marks these debug labels and markers as state, but no later command reads
    # what they set. A stage that sent them again would unbalance the app's labels.
    NOT_STATE_CMD_NAMES = {
        'vkCmdBeginDebugUtilsLabelEXT',
        'vkCmdDebugMarkerBeginEXT',
        'vkCmdDebugMarkerEndEXT',
        'vkCmdDebugMarkerInsertEXT',
        'vkCmdEndDebugUtilsLabelEXT',
        'vkCmdInsertDebugUtilsLabelEXT',
    }

    def __init__(
        self, err_file=sys.stderr, warn_file=sys.stderr, diag_file=sys.stdout
    ):
        VulkanConsumerStageHeaderGenerator.__init__(
            self,
            err_file=err_file,
            warn_file=warn_file,
            diag_file=diag_file
        )
        self.draw_cmd_names = set()
        self.state_cmd_names = set()

    def genCmd(self, cmdinfo, name, alias, protect=None):
        """Method override."""
        VulkanConsumerStageHeaderGenerator.genCmd(
            self, cmdinfo, name, alias, protect
        )

        # reg.py gives an alias a copy of the aliased command's element, so an alias
        # such as vkCmdDrawIndirectCountKHR has the same attributes as its target.
        tasks = (cmdinfo.elem.get('tasks') or '').split(',')
        inside = cmdinfo.elem.get('renderpass') == 'inside'
        if 'action' in tasks and inside and name not in self.NOT_DRAW_CMD_NAMES:
            self.draw_cmd_names.add(name)

        # A command that also acts, such as vkCmdBeginQuery, opens a scope, so only pure
        # state qualifies. A command that is valid only inside a render pass belongs to
        # one instance, so it is left out too.
        if tasks == ['state'] and not inside and name not in self.NOT_STATE_CMD_NAMES:
            self.state_cmd_names.add(name)

    def write_class_contents(self):
        """Method override."""
        for cmd in self.get_all_filtered_cmd_names():
            if not cmd.startswith('vkCmd'):
                continue

            info = self.all_cmd_params[cmd]
            return_type = info[0]
            values = info[2]

            decl = self.make_consumer_func_decl(
                return_type, 'Process_' + cmd, values
            )

            if cmd in self.draw_cmd_names:
                process = 'ProcessDraw'
            elif cmd in self.state_cmd_names:
                process = 'ProcessStateCommand'
            else:
                process = 'ProcessCommand'

            cmddef = '\n' + self.indent(
                decl + ' override {{ {}(call_info, args); }}'.format(process),
                self.INDENT_SIZE
            )

            write(cmddef, file=self.outFile)
