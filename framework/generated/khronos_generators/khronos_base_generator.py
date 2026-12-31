#!/usr/bin/python3 -i
#
# Copyright (c) 2018-2021 Valve Corporation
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
#
# The content of this file was derived from the Khronos Registry cgenerator.py
# and related Python files found in the KhronosGroup/Vulkan-Headers GitHub repository.
#
# Copyright (c) 2013-2016 The Khronos Group Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import os
import re
import sys
import json
import copy
from collections import OrderedDict
from generator import GeneratorOptions, OutputGenerator, noneStr, regSortFeatures
from generated_file_util import finish_output_file

def write(*args, **kwargs):
    file = kwargs.pop('file', sys.stdout)
    end = kwargs.pop('end', '\n')
    file.write(' '.join(str(arg) for arg in args))
    file.write(end)

def make_re_string(list, default=None):
    """Turn a list of strings into a regexp string matching exactly those strings.
    From Khronos genvk.py
    """
    if (len(list) > 0) or (default is None):
        return '^(' + '|'.join(list) + ')$'
    else:
        return default

def make_include_list(includes, quote='"', blank_line=True):
    if not len(includes):
        return []

    q0=quote
    if q0 == '<':
        q1='>'
    else:
        q1=q0

    include_list = []
    for name in includes:
        if name:
            include_list.append(f'#include {q0}{name}{q1}')
        else:
            include_list.append('')

    if blank_line:
        include_list.append('')

    return include_list

def make_namespace_list(spaces, op):
    if op == 'END':
        spaces = reversed(spaces)
    elif op != 'BEGIN':
        raise RuntimeError("Invalid namespace operation: " + op)

    space_list = [f'GFXRECON_{op}_NAMESPACE({space})' for space in spaces]
    return space_list

def make_guard_list(guards, op):
    if not len(guards):
        return []

    if op == 'END':
        guards = reversed(guards)
        guard_list = ['']
        guard_list.extend([f'#endif // {noun}' for (verb, noun) in guards])
    elif op == 'BEGIN':
        guard_list = [f'#{verb} {noun}' for (verb, noun) in guards]
        guard_list.append('')
    else:
        raise RuntimeError("Invalid guard list operation: " + op)

    return guard_list

class ApiData():
    """ApiData - Class to store various Khronos API data.

    Members:
        api_name                    - The name of the API
        api_class_prefix            - The prefix to use for classes in this API
        camel_guard                 - The CamelCase guardstring for this API
        snake_guard                 - The snake_case guardstring for this API
        wrapper_prefix              - The prefix used to wrap namespaces
        command_prefix              - The prefix used to identify commands belonging to this Khronos API
        type_prefix                 - The prefix used to identify types belonging to this Khronos API
        struct_type_enum            - The enum type used to define structure types for this Khronos API
        struct_type_prefix          - The prefix used in the enum to identify the structure type enum value
        struct_type_variable        - The variable name used to identify structure types for this Khronos API
        struct_type_func_prefix     - The function prefix to use for structure type related functoins for this Khronos API
        base_in_struct              - The base input structure defined in this Khronos API
        base_out_struct             - The base output structure defined in this Khronos API
        extended_struct_variable    - The extended struct varible name used in this Khronos API
        extended_struct_func_prefix - The function prefix to use for extended struct functions for this Khronos API.
        extended_struct_node_prefix - The type prefix to use for extended struct nodes for this Khronos API.
        boolean_type                - The type used by the API for booleans
        flags_type                  - The type used for general flags in the API
        flags_64_type               - The type used for 64-bit flags in the API
        void_func_pointer_type      - The type for the void function pointer
        return_const_ptr_on_extended- Return a constant on extended pointer types
        supports_handles            - This API supports Handles
        handle_func_name_mod        - The name used to indicate a function is processing handles
        supports_atoms              - This API supports Atoms as a type
        atom_func_name_mod          - The name used to indicate a function is processing atoms
        supports_opaques            - This API supports Opaques as a type
        opaque_func_name_mod        - The name used to indicate a function is processing opaque
        return_type_enum            - The name of the enum type used to return common return values
        return_type_success_value   - The value of a successs
        instance_type               - The name of the type used to store an instance
        get_instance_proc_addr      - The name of the function to get instance proc addresses
        create_instance_app_func    - The name of the function to create an instance through an application
        create_instance_layer_func  - The name of the function to create an instance through a layer
        destroy_instance_func       - The name of the function to destroy an instance
        has_device                  - Boolean indicating if a device object is supported
        device_type                 - The name of the type used to store a device
        get_device_proc_addr        - The name of the function to get device proc addresses
        create_device_func          - The name of the function to create a device
        destroy_device_func         - The name of the function to destroy a device
        has_pool_allocations        - Boolean indicating if pool allocations are supported
        default_handle_atom_value   - Default value for handles and atoms
        default_value_for_type      - Default values for specific types
        length_cast_to_size_t       - Types that must be cast to size_t when used as length
    """
    def __init__(
            self,
            api_name,
            api_class_prefix,
            camel_guard,
            snake_guard,
            wrapper_prefix,
            command_prefix,
            type_prefix,
            struct_type_enum,
            struct_type_prefix,
            struct_type_variable,
            struct_type_func_prefix,
            base_in_struct,
            base_out_struct,
            extended_struct_variable,
            extended_struct_func_prefix,
            extended_struct_node_prefix,
            boolean_type,
            flags_type,
            flags_64_type,
            void_func_pointer_type,
            return_const_ptr_on_extended,
            supports_handles,
            handle_func_name_mod,
            supports_atoms,
            atom_func_name_mod,
            supports_opaques,
            opaque_func_name_mod,
            return_type_enum,
            return_type_success_value,
            instance_type,
            get_instance_proc_addr,
            create_instance_app_func,
            create_instance_layer_func,
            destroy_instance_func,
            has_device,
            device_type,
            get_device_proc_addr,
            create_device_func,
            destroy_device_func,
            has_pool_allocations,
            default_handle_atom_value,
            default_value_for_type,
            length_cast_to_size_t,
    ):
        self.api_name = api_name
        self.api_class_prefix = api_class_prefix
        self.camel_guard = camel_guard
        self.snake_guard = snake_guard
        self.wrapper_prefix = wrapper_prefix
        self.command_prefix = command_prefix
        self.struct_type_enum = struct_type_enum
        self.type_prefix = type_prefix
        self.struct_type_prefix = struct_type_prefix
        self.struct_type_variable = struct_type_variable
        self.struct_type_func_prefix = struct_type_func_prefix
        self.base_in_struct = base_in_struct
        self.base_out_struct = base_out_struct
        self.extended_struct_variable = extended_struct_variable
        self.extended_struct_func_prefix = extended_struct_func_prefix
        self.extended_struct_node_prefix = extended_struct_node_prefix
        self.boolean_type = boolean_type
        self.flags_type = flags_type
        self.flags_64_type = flags_64_type
        self.void_func_pointer_type = void_func_pointer_type
        self.return_const_ptr_on_extended = return_const_ptr_on_extended
        self.supports_handles = supports_handles
        self.handle_func_name_mod = handle_func_name_mod
        self.supports_atoms = supports_atoms
        self.atom_func_name_mod = atom_func_name_mod
        self.supports_opaques = supports_opaques
        self.opaque_func_name_mod  = opaque_func_name_mod
        self.return_type_enum = return_type_enum
        self.return_type_success_value  = return_type_success_value
        self.instance_type = instance_type
        self.get_instance_proc_addr = get_instance_proc_addr
        self.create_instance_app_func = create_instance_app_func
        self.create_instance_layer_func = create_instance_layer_func
        self.destroy_instance_func = destroy_instance_func
        self.has_device = has_device
        self.device_type = device_type
        self.get_device_proc_addr = get_device_proc_addr
        self.create_device_func = create_device_func
        self.destroy_device_func = destroy_device_func
        self.has_pool_allocations = has_pool_allocations
        self.default_handle_atom_value = default_handle_atom_value
        self.default_value_for_type = { **default_value_for_type }
        self.length_cast_to_size_t = length_cast_to_size_t

class BeginEndFileData():
    def __init__(self):
        # Begin and Endfile information to dry-up derived classes
        self.guards = []              # if/ifdef/ifndef, condition expression pairs to guard files
        self.specific_headers = []    # Header files for this specific generator
        self.common_api_headers = []  # Header files for all generators this API
        self.system_headers = []      # System headers (i.e <foo> includes)
        self.pre_namespace_code = []  # Additional custom code that needs to be before the namespace begins
        self.post_namespace_code = [] # Additional custom code that needs to be after the namespace ends
        self.namespaces = []          # List of namespaces to begin and end the file

class ValueInfo():
    """ValueInfo - Class to store parameter/struct member information.
    Contains information descripting Khronos API call parameters and struct members.

    Members:
      name - Parameter/struct member name of the value.
      prefix - The prefix to use for the value when generating code.  This is used to identify the variable as a member of an args struct, a pointer decoder, etc.
      prefixed_name - The name of the value with the args prefix.
      base_type - Undecorated typename of the value.
      full_type - Fully qualified typename of the value.
      pointer_count - Number of '*' characters in the type declaration.
      array_length - The parameter that specifies the number of elements in an array, or None if the value is not an array.
      array_capacity - The max size of a statically allocated array, or None for a dynamically allocated array.
      array_dimension - Number of the array dimension
      platform_base_type - For platform specific type definitions, stores the original base_type declaration before platform to trace type substitution.
      platform_full_type - For platform specific type definitions, stores the original full_type declaration before platform to trace type substitution.
      bitfield_width -
      is_pointer - True if the value is a pointer.
      is_optional - True if the value is optional
      is_array - True if the member is an array.
      is_dynamic - True if the memory for the member is an array and it is dynamically allocated.
      is_const - True if the member is a const.
      selector - For a union member of a struct, the name of the sibling member that selects the active union member.
      selection - For a member of a union, the list of selector values that make it the active member.
    """

    def __init__(
        self,
        name,
        base_type,
        full_type,
        pointer_count=0,
        array_length=None,
        array_length_value=None,
        array_capacity=None,
        array_dimension=None,
        platform_base_type=None,
        platform_full_type=None,
        bitfield_width=None,
        is_const=False,
        is_optional=False,
        is_com_outptr=False,
        prefix='',
        op='->',
        selector=None,
        selection=None,
    ):
        self.name = name
        self.prefix = prefix
        self.op = op
        self.prefixed_name = f'{self.prefix}{name}'
        self.base_type = base_type
        self.full_type = full_type
        self.pointer_count = pointer_count
        self.array_length = array_length
        self.prefixed_array_length = array_length
        if not array_length is None:
            if array_length.startswith('('):
                # Edge case for array length expressions.
                self.prefixed_array_length = f'({self.prefix}{array_length[1:]}'
            elif not array_length.isdigit():
                self.prefixed_array_length = f'{self.prefix}{array_length}'
        self.array_length_value = array_length_value
        self.array_capacity = array_capacity
        self.array_dimension = array_dimension
        self.platform_base_type = platform_base_type
        self.platform_full_type = platform_full_type
        self.bitfield_width = bitfield_width

        self.is_pointer = True if pointer_count > 0 else False
        self.is_optional = is_optional
        self.is_array = True if array_length else False
        self.is_dynamic = True if not array_capacity else False
        self.is_const = is_const
        self.is_com_outptr = is_com_outptr
        self.selector = selector
        self.selection = selection if selection else []



class KhronosBaseGeneratorOptions(GeneratorOptions):
    """KhronosBaseGeneratorOptions - subclass of GeneratorOptions.
    Options for Khronos API parameter encoding and decoding C++ code generation.

    Adds options used by FrameworkGenerator objects during C++ language
    code generation.

    Additional members
      blacklists - Path to JSON file listing apicalls and structs to ignore.
      platform_types - Path to JSON file listing platform (WIN32, X11, etc.)
        specific types that are defined outside of the Khronos API header.

    Additional members (from Khronos Registry COptionsGenerator)
      prefix_text - list of strings to prefix generated header with
        (usually a copyright statement + calling convention macros).
      protect_file - True if multiple inclusion protection should be
        generated (based on the filename) around the entire header.
      apicall - string to use for the function declaration prefix,
        such as APICALL on Windows.
      apientry - string to use for the calling convention macro,
        in typedefs, such as APIENTRY.
      apientryp - string to use for the calling convention macro
        in function pointer typedefs, such as APIENTRYP.
      indent_func_proto - True if prototype declarations should put each
        parameter on a separate line
      indent_func_pointer - True if typedefed function pointers should put each
        parameter on a separate line
      align_func_param - if nonzero and parameters are being put on a
        separate line, align parameter names at the specified column
      replay_overrides - Path to JSON file listing Vulkan API calls to
        override on replay.
      replay_frame_loop_overrides - Path to JSON file listing Vulkan API calls to
        override in frame loop code generation
      dump_resources_overrides - Path to JSON file listing Vulkan API
        calls to override on replay.
      replay_async_overrides - Path to JSON file listing Vulkan API calls
        to override on replay.
      extra_headers - headers to include in addition to the standard Khronos API
      extra_manual_commands - Commands to suppress generation of for this generator
      begin_end_file_data - Includes and namespace needed at begin/end file time
    """

    def __init__(
        self,
        blacklists=None,  # Path to JSON file listing apicalls and structs to ignore.
        platform_types=None,  # Path to JSON file listing platform (WIN32, X11, etc.) defined types.
        # Khronos CGeneratorOptions
        filename=None,
        directory='.',
        prefix_text='',
        protect_file=False,
        protect_feature=True,
        conventions=None,
        apicall='',
        apientry='',
        apientryp='',
        indent_func_proto=True,
        align_func_param=48,
        sort_procedure=None,
        apiname='',
        profile=None,
        versions=None,
        emit_versions=None,
        default_extensions=None,
        add_extensions=None,
        remove_extensions=None,
        emit_extensions=None,
        replay_overrides=None,
        replay_frame_loop_overrides=None,
        dump_resources_overrides=None,
        replay_async_overrides=None,
        extra_headers=[],
        extra_manual_commands=[],
    ):
        GeneratorOptions.__init__(
            self,
            conventions=conventions,
            filename=filename,
            directory=directory,
            apiname=apiname,
            profile=profile,
            versions=versions,
            emitversions=emit_versions,
            defaultExtensions=default_extensions,
            addExtensions=add_extensions,
            removeExtensions=remove_extensions,
            emitExtensions=emit_extensions,
            sortProcedure=sort_procedure
        )
        self.blacklists = blacklists
        self.platform_types = platform_types
        self.replay_overrides = replay_overrides
        self.replay_frame_loop_overrides = replay_frame_loop_overrides
        self.dump_resources_overrides = dump_resources_overrides
        self.replay_async_overrides = replay_async_overrides
        # Khronos CGeneratorOptions
        self.prefix_text = prefix_text
        self.protect_file = protect_file
        self.protect_feature = protect_feature
        self.apicall = apicall
        self.apientry = apientry
        self.apientryp = apientryp
        self.indent_func_proto = indent_func_proto
        self.align_func_param = align_func_param
        self.code_generator = True
        self.extra_headers = copy.copy(extra_headers)
        self.extra_manual_commands = copy.copy(extra_manual_commands)
        self.begin_end_file_data = BeginEndFileData()

class KhronosBaseGenerator(OutputGenerator):
    """KhronosBaseGenerator - subclass of OutputGenerator.
    Base class providing common operations used to generate C++-language code for framework
      components that encode and decode Khronos API parameters.
    Base class for Khronos API parameter encoding and decoding generators.
    """

    def __init__(
        self,
        err_file=sys.stderr,
        warn_file=sys.stderr,
        diag_file=sys.stdout
    ):
        OutputGenerator.__init__(self, err_file, warn_file, diag_file)
        # These API calls should not be processed by the code generator.  They require special implementations.
        self.APICALL_BLACKLIST = []

        self.APICALL_ENCODER_BLACKLIST = []

        self.APICALL_DECODER_BLACKLIST = []

        # These method calls should not be processed by the code generator.  They require special implementations.
        self.METHODCALL_BLACKLIST = []

        # These structures should not be processed by the code generator.  They require special implementations.
        self.STRUCT_BLACKLIST = []

        # These structures should be ignored for handle mapping/unwrapping. They require special implementations.
        self.STRUCT_MAPPERS_BLACKLIST = []

        # Platform specific basic types that have been defined externally from the current API's headers
        self.PLATFORM_TYPES = {}

        # Platform specific structure types that have been defined extarnally to the current API's headers
        self.PLATFORM_STRUCTS = []

        self.GENERIC_HANDLE_APICALLS = {}

        self.MAP_STRUCT_TYPE = {}
        self.GENERIC_HANDLE_APICALLS = {}
        self.GENERIC_HANDLE_STRUCTS = {}

        self.REPLACE_TYPE = {}

        # These types represent pointers to non-Khronos objects that were written as 64-bit address IDs.
        self.EXTERNAL_OBJECT_TYPES = ['void', 'Void']

        # Commands for which no code generation should be done
        self.MANUALLY_GENERATED_COMMANDS = set()

        # Map of Khronos function names to override function names.  Calls to Khronos functions in the map
        # will be replaced by the override value.
        self.REPLAY_OVERRIDES = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_HANDLE_OVERRIDES = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_HANDLES_OVERRIDES = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_FREE_SINGLE_HANDLE_OVERRIDES = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_BIND_MEMORY = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_BIND_MEMORY = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_NOT_FULLY_IMPLEMENTED = {}
        self.REPLAY_FRAME_LOOP_RESOURCE_FREE_NOT_FULLY_IMPLEMENTED = {}
        self.DUMP_RESOURCES_OVERRIDES = {}
        self.REPLAY_ASYNC_OVERRIDES = {}

        # Add these structs as chainable even though they aren't chainable in the
        # spec, in order to handle captures created by some customized versions
        # of GFXR
        self.ADD_AS_CHAINABLE_STRUCTS = []

        # The list of supported subsets
        self.SUPPORTED_SUBSETS = []

        # Default C++ code indentation size.
        self.INDENT_SIZE = 4

        # Typenames
        self.base_types = dict()  # Set of current API's basetypes
        self.union_names = set()  # Set of current API's union typenames
        self.handle_names = set()  # Set of current API's handle typenames
        self.handle_aliases = dict() # Map of handle aliases
        self.handle_object_types = dict()  # Map of handle typenames
        self.dispatchable_handle_names = set()  # Set of current API's dispatchable handle typenames
        self.flags_types = dict()  # Map of flags types
        self.flags_type_aliases = dict()  # Map of flags type aliases
        self.flags_to_enum_bits = dict() # Map of flags to enum bits
        self.enum_bits_to_flag = dict() # Map of enum bits to flag type
        self.enum_names = set()  # Set of current API's  enumeration typenames
        self.enumAliases = dict()  # Map of enum names to aliases
        self.enumEnumerants = dict()  # Map of enum names to enumerants

        # Basetypes and their corresponding encode command type
        self.encode_types = dict()
        self.encode_types['int8_t'] = 'Int8'
        self.encode_types['int16_t'] = 'Int16'
        self.encode_types['int32_t'] = 'Int32'
        self.encode_types['int64_t'] = 'Int64'
        self.encode_types['uint8_t'] = 'UInt8'
        self.encode_types['uint16_t'] = 'UInt16'
        self.encode_types['uint32_t'] = 'UInt32'
        self.encode_types['uint64_t'] = 'UInt64'

        # Command parameter and struct member data for the current feature
        self.struct_names = set()                                # Set of current API's struct typenames
        self.struct_type_names = OrderedDict()                   # Map of current API's struct type enums
        self.all_possible_extendable_structs = set()             # Set of all possible extendable structures
        self.all_extended_structs = dict()                       # Map of all extended struct names
        self.children_structs = dict()                           # Map of children struct names to lists of child struct names
        self.all_struct_members = OrderedDict()                  # Map of struct names to lists of per-member ValueInfo
        self.feature_struct_members = OrderedDict()              # Map of per-feature struct names to lists of per-member ValueInfo
        self.all_struct_aliases = OrderedDict()                  # Map of struct names to aliases
        self.feature_struct_aliases = OrderedDict()              # Map of per-feature struct names to aliases
        self.all_union_members = OrderedDict()                   # Map of union names to lists of per-member ValueInfo
        self.feature_union_members = OrderedDict()               # Map of per-feature union names to lists of per-member ValueInfo
        self.all_union_aliases = OrderedDict()                   # Map of union names to aliases
        self.feature_union_aliases = OrderedDict()               # Map of per-feature union names to aliases
        self.extension_structs_with_handles = OrderedDict()      # Map of extension struct names to a Boolean value indicating that a struct member has a handle type
        self.extension_structs_with_handle_ptrs = OrderedDict()  # Map of extension struct names to a Boolean value indicating that a struct member with a handle type is a pointer
        self.structs_with_null_pnexts = None                     # Set of structure names whose pNext must be null

        self.all_cmd_params = OrderedDict()                    # Map of cmd names to lists of per-parameter ValueInfo
        self.feature_cmd_params = OrderedDict()                # Map of cmd names to lists of per-parameter ValueInfo

        self.structs_with_handles = OrderedDict(
        )  # Map of structures with handles
        self.structs_with_handle_ptrs = set(
        )  # Set of structures with handles
        self.unions_with_handles = OrderedDict()  # Map of union names to their members with handles
        self.unions_with_handle_ptrs = set()  # Set of unions with a member that holds handle pointers

        self.atom_names = set()  # Set of current API's Atom typenames
        self.atom_aliases = dict()  # Map of current API's Atom aliases
        self.opaque_names = set()  # Set of current API's Opaque typenames
        self.opaque_aliases = dict()  # Map of current API's Opaque aliases

        # Data for every supported Khronos API
        # TODO: Eventually, we should move this info into a data file that we read (JSON?)
        self.valid_khronos_supported_api_data = []
        self.valid_khronos_supported_api_data.append(
            ApiData(
                api_name='Vulkan',
                api_class_prefix='Vulkan',
                camel_guard='Vulkan',
                snake_guard='vulkan',
                wrapper_prefix='vulkan_wrappers',
                command_prefix='vk',
                struct_type_enum='VkStructureType',
                type_prefix='Vk',
                struct_type_prefix='VK_STRUCTURE_TYPE_',
                struct_type_variable='sType',
                struct_type_func_prefix='SType',
                base_in_struct='VkBaseInStructure',
                base_out_struct='VkBaseOutStructure',
                extended_struct_variable='pNext',
                extended_struct_func_prefix='PNext',
                extended_struct_node_prefix='PNext',
                boolean_type='VkBool32',
                flags_type='VkFlags',
                flags_64_type='VkFlags64',
                void_func_pointer_type='PFN_vkVoidFunction',
                return_const_ptr_on_extended=True,
                supports_handles=True,
                handle_func_name_mod='Handle',
                supports_atoms=False,
                atom_func_name_mod='',
                supports_opaques=False,
                opaque_func_name_mod='',
                return_type_enum='VkResult',
                return_type_success_value='VK_SUCCESS',
                instance_type='VkInstance',
                get_instance_proc_addr='vkGetInstanceProcAddr',
                create_instance_app_func='vkCreateInstance',
                create_instance_layer_func='',
                destroy_instance_func='vkDestroyInstance',
                has_device=True,
                device_type='VkDevice',
                get_device_proc_addr='vkGetDeviceProcAddr',
                create_device_func='vkCreateDevice',
                destroy_device_func='vkDestroyDevice',
                has_pool_allocations=True,
                default_handle_atom_value='VK_NULL_HANDLE',
                default_value_for_type = { },
                length_cast_to_size_t = { 'VkDeviceSize' },
            )
        )

        self.valid_khronos_supported_api_data.append(
            ApiData(
                api_name='OpenXR',
                api_class_prefix='OpenXr',
                camel_guard='OpenXr',
                snake_guard='openxr',
                wrapper_prefix='openxr_wrappers',
                command_prefix='xr',
                struct_type_enum='XrStructureType',
                type_prefix='Xr',
                struct_type_prefix='XR_TYPE_',
                struct_type_variable='type',
                struct_type_func_prefix='Type',
                base_in_struct='XrBaseInStructure',
                base_out_struct='XrBaseOutStructure',
                extended_struct_variable='next',
                extended_struct_func_prefix='Next',
                extended_struct_node_prefix='OpenXrNext',
                boolean_type='XrBool32',
                flags_type='',
                flags_64_type='XrFlags64',
                void_func_pointer_type='PFN_xrVoidFunction',
                return_const_ptr_on_extended=False,
                supports_handles=True,
                handle_func_name_mod='Handle',
                supports_atoms=True,
                atom_func_name_mod='Atom',
                supports_opaques=True,
                opaque_func_name_mod='Opaque',
                return_type_enum='XrResult',
                return_type_success_value='XR_SUCCESS',
                instance_type='XrInstance',
                get_instance_proc_addr='xrGetInstanceProcAddr',
                create_instance_app_func='xrCreateInstance',
                create_instance_layer_func='xrCreateApiLayerInstance',
                destroy_instance_func='xrDestroyInstance',
                has_device=False,
                device_type='',
                get_device_proc_addr='',
                create_device_func='',
                destroy_device_func='',
                has_pool_allocations=False,
                default_handle_atom_value='XR_NULL_HANDLE',
                default_value_for_type={
                    # There doesn't seem to be an automated way to get this from the registry
                    # These were found by searching for 'define XR_NULL_' in the OpenXr spec
                    'XrSystemId': 'XR_NULL_SYSTEM_ID',
                    'XrPath': 'XR_NULL_PATH',
                    'XrRenderModelKeyFB': 'XR_NULL_RENDER_MODEL_KEY_FB',
                    'XrControllerModelKeyMSFT': 'XR_NULL_CONTROLLER_MODEL_KEY_MSFT',
                    # No default value is given in the spec for ATOM or OPAQUE, but this maintains
                    # consistency with the openxr-experimental branch
                    'XR_DEFINE_ATOM': '0',
                    'XR_DEFINE_OPAQUE_64': '0',
                },
                length_cast_to_size_t = set(),
            )
        )

    def __load_blacklists(self, filename):
        lists = json.loads(open(filename, 'r').read())
        self.APICALL_BLACKLIST += lists['functions-all']
        self.APICALL_ENCODER_BLACKLIST += lists['functions-encoder']
        self.APICALL_DECODER_BLACKLIST += lists['functions-decoder']
        self.STRUCT_BLACKLIST += lists['structures']
        if 'classmethods' in lists:
            for class_name, method_list in lists['classmethods'].items():
                for method_name in method_list:
                    self.METHODCALL_BLACKLIST.append(
                        class_name + '_' + method_name
                    )

    def __load_platform_types(self, filename):
        platforms = json.loads(open(filename, 'r').read())
        for platform_name in platforms:
            platform = platforms[platform_name]
            platform_types = platform['types']
            platform_types.update(self.REPLACE_TYPE)

            for type in platform_types:
                self.PLATFORM_TYPES[type] = platform_types[type]

            platform_structs = platform['structs']
            if platform_structs:
                self.PLATFORM_STRUCTS += platform_structs

    def __load_replay_overrides(
        self, filename, replay_frame_loop_overrides_filename,
        dump_resources_overrides_filename,
        replay_async_overrides_filename
    ):
        if filename is not None:
            overrides = json.loads(open(filename, 'r').read())
            self.REPLAY_OVERRIDES = overrides['functions']

        if replay_frame_loop_overrides_filename is not None:

            frame_loop_overrides = json.loads(
                open(replay_frame_loop_overrides_filename , 'r').read()
            )
            self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_HANDLE_OVERRIDES = frame_loop_overrides[
                'resourceAllocateSingleHandle']
            self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_HANDLES_OVERRIDES = frame_loop_overrides[
                'resourceAllocateMultipleHandles']
            self.REPLAY_FRAME_LOOP_RESOURCE_FREE_SINGLE_HANDLE_OVERRIDES = frame_loop_overrides[
                'resourceFreeSingleHandle']
            self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_SINGLE_BIND_MEMORY = frame_loop_overrides[
                'resourceSingleBindMemory']
            self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_MULTIPLE_BIND_MEMORY = frame_loop_overrides[
                'resourceMultipleBindMemory']
            self.REPLAY_FRAME_LOOP_RESOURCE_ALLOCATE_NOT_FULLY_IMPLEMENTED = frame_loop_overrides[
                'resourceAllocateNotFullyImplemented']
            self.REPLAY_FRAME_LOOP_RESOURCE_FREE_NOT_FULLY_IMPLEMENTED = frame_loop_overrides[
                'resourceFreeNotFullyImplemented']
        if dump_resources_overrides_filename is not None:
            dump_resources_overrides = json.loads(
                open(dump_resources_overrides_filename, 'r').read()
            )
            self.DUMP_RESOURCES_OVERRIDES = dump_resources_overrides[
                'functions']

        if replay_async_overrides_filename is not None:
            replay_async_overrides = json.loads(
                open(replay_async_overrides_filename, 'r').read()
            )
            self.REPLAY_ASYNC_OVERRIDES = replay_async_overrides['functions']

    def beginFile(self, gen_opts):
        """Method override."""
        # Base class saves gen_opts as self.genOpts
        OutputGenerator.beginFile(self, gen_opts)


        if gen_opts.blacklists:
            self.__load_blacklists(gen_opts.blacklists)

        if gen_opts.platform_types:
            self.__load_platform_types(gen_opts.platform_types)

            # Platform defined struct processing must be implemented manually,
            # so these structs will be added to the blacklist.
            self.STRUCT_BLACKLIST += self.PLATFORM_STRUCTS

        if (
            gen_opts.replay_overrides or gen_opts.replay_frame_loop_overrides or
            gen_opts.dump_resources_overrides or gen_opts.replay_async_overrides
        ):
            self.__load_replay_overrides(
                gen_opts.replay_overrides,
                gen_opts.replay_frame_loop_overrides,
                gen_opts.dump_resources_overrides,
                gen_opts.replay_async_overrides
            )

        # User-supplied prefix text, if any (list of strings)
        if (gen_opts.prefix_text):
            for s in gen_opts.prefix_text:
                write(s, file=self.outFile)

        # Multiple inclusion protection & C++ wrappers.
        if (gen_opts.protect_file and gen_opts.filename):
            self.header_sym = 'GFXRECON_' + os.path.basename(
                gen_opts.filename
            ).replace('.h', '_H').upper()
            write('#ifndef ', self.header_sym, file=self.outFile)
            write('#define ', self.header_sym, file=self.outFile)
            self.newline()

        self.MANUALLY_GENERATED_COMMANDS.update(gen_opts.extra_manual_commands)

        begin_end = gen_opts.begin_end_file_data

        body = []
        body.extend(make_guard_list(begin_end.guards, op='BEGIN'))
        body.extend(make_include_list(begin_end.specific_headers))
        body.extend(make_include_list(begin_end.common_api_headers))
        body.extend(make_include_list(self.get_extra_headers(gen_opts)))
        body.extend(make_include_list(begin_end.system_headers, quote='<'))
        body.extend(begin_end.pre_namespace_code)
        body.extend(make_namespace_list(begin_end.namespaces, op='BEGIN'))

        if len(body):
            write('\n'.join(body), file=self.outFile)

    def get_extra_headers(self, gen_opts):
        """ Fetch and cleanup extra header names
        """
        slash_cleanup = lambda path : re.sub(r'\\', '/', path)
        headers = [ slash_cleanup(header) for header in gen_opts.extra_headers ]
        return headers

    def endFile(self):
        """Method override."""

        # End namespaces beginFile started (empty list is safe)
        body = make_namespace_list(self.genOpts.begin_end_file_data.namespaces, op='END')
        # Post-namespace custom code (if any)
        body.extend(self.genOpts.begin_end_file_data.post_namespace_code)
        # End file guards (if any)
        body.extend(make_guard_list(self.genOpts.begin_end_file_data.guards, op='END'))

        # Finish C++ wrapper and multiple inclusion protection
        if (self.genOpts.protect_file and self.genOpts.filename):
            body.extend(('', '#endif // {}'.format(self.header_sym)))

        if len(body):
            write('\n'.join(body), file=self.outFile)

        # Finish processing as the superclass would, leaving an unchanged target untouched
        finish_output_file(self)

    def get_feature_protect(self, interface):
        """Intended to be overridden."""
        return None

    def need_feature_generation(self):
        """Indicates that the current feature has C++ code to generate.
        The subclass should override this method."""
        return False

    def generate_feature(self):
        """Performs C++ code generation for the feature.
        The subclass should override this method."""

    def beginFeature(self, interface, emit):
        """Method override. Start processing in superclass."""
        OutputGenerator.beginFeature(self, interface, emit)

        # Reset feature specific data sets
        self.feature_struct_members = OrderedDict()
        self.feature_struct_aliases = OrderedDict()
        self.feature_cmd_params = OrderedDict()

        # Some generation cases require that extra feature protection be suppressed
        if self.genOpts.protect_feature:
            self.featureExtraProtect = self.get_feature_protect(interface)

    def endFeature(self):
        """Method override. Generate code for the feature."""
        if self.emit and self.need_feature_generation():
            if (self.featureExtraProtect is not None):
                write('#ifdef', self.featureExtraProtect, file=self.outFile)

            self.generate_feature()

            if (self.featureExtraProtect is not None):
                write(
                    '#endif /*',
                    self.featureExtraProtect,
                    '*/',
                    file=self.outFile
                )

        # Finish processing in superclass
        OutputGenerator.endFeature(self)

    def is_resource_dump_class(self):
        return True if ('ReplayDumpResources' in self.__class__.__name__) else False

    def is_dump_resources_api_call(self, call_name):
        return False

    def is_struct(self, base_type):
        """Check for struct type."""
        if (
            (base_type in self.struct_names)
            or (base_type in self.PLATFORM_STRUCTS)
        ):
            return True
        return False

    def is_handle(self, base_type):
        """Check if handle.  The subclass may override this method."""
        if base_type in self.handle_names:
            return True
        return False

    def is_atom(self, base_type):
        for api_data in self.valid_khronos_supported_api_data:
            if (api_data.supports_atoms and
                base_type.startswith(api_data.type_prefix) and
                base_type in self.atom_names):
                return True
        return False

    def is_opaque(self, base_type):
        for api_data in self.valid_khronos_supported_api_data:
            if (api_data.supports_opaques and
                base_type.startswith(api_data.type_prefix) and
                base_type in self.opaque_names):
                return True
        return False

    def is_handle_like(self, base_type):
        if (self.is_handle(base_type) or
            self.is_atom(base_type) or
            self.is_opaque(base_type)):
            return True
        return False

    def get_handle_func_name_modifier(self, base_type):
        for api_data in self.valid_khronos_supported_api_data:
            if (api_data.supports_handles and
                base_type.startswith(api_data.type_prefix) and
                (base_type in self.handle_names or base_type in self.structs_with_handles)):
                return api_data.handle_func_name_mod
        return ''

    def get_atom_func_name_modifier(self, base_type):
        for api_data in self.valid_khronos_supported_api_data:
            if (api_data.supports_atoms and
                base_type.startswith(api_data.type_prefix) and
                base_type in self.atom_names):
                return api_data.atom_func_name_mod
        return ''

    def get_opaque_func_name_modifier(self, base_type):
        for api_data in self.valid_khronos_supported_api_data:
            if (api_data.supports_opaques and
                base_type.startswith(api_data.type_prefix) and
                base_type in self.opaque_names):
                return api_data.opaque_func_name_mod
        return ''

    def get_handle_like_func_name_modifier(self, base_type):
        if (self.is_handle(base_type) or base_type in self.structs_with_handles):
            return self.get_handle_func_name_modifier(base_type)
        if (self.is_atom(base_type)):
            return self.get_atom_func_name_modifier(base_type)
        if (self.is_opaque(base_type)):
            return self.get_opaque_func_name_modifier(base_type)
        return ''

    def get_default_handle_atom_value(self, base_type):
        if base_type :
            api_data=self.get_api_data_from_type(base_type)
        else:
            api_data = self.get_api_data()

        if api_data:
            return api_data.default_handle_atom_value

        return 'UNKNOWN_NULL_HANDLE'

    def has_basetype(self, base_type):
        if base_type in self.base_types and self.base_types[base_type] is not None:
            return True
        return False

    def get_basetype(self, base_type):
        return self.base_types[base_type]

    def is_dispatchable_handle(self, base_type):
        """Check for dispatchable handle type."""
        if base_type in self.dispatchable_handle_names:
            return True
        return False

    def is_enum(self, base_type):
        """Check for enum type."""
        if base_type in self.enum_names:
            return True
        return False

    def is_union(self, value):
        """Check for union type.  The subclass may override this method."""
        return False

    def is_flags(self, base_type):
        """Check for flags (bitmask) type."""
        if base_type in self.flags_types:
            return True
        return False

    # Return true if the type passed in is used to hold a set of bitwise flags
    # that is 64 bits wide.
    def is_64bit_flags(self, flag_type):
        if flag_type in self.flags_types:
            for api_data in self.valid_khronos_supported_api_data:
                if (flag_type.startswith(api_data.type_prefix) and
                    self.flags_types[flag_type] == api_data.flags_64_type):
                    return True
        return False

    # Return true if the enum or 64 bit pseudo enum passed-in represents a set
    # of bitwise flags.
    # Note, all 64 bit pseudo-enums represent flags since the only reason to go to
    # 64 bits is to allow more than 32 flags to be represented.
    def is_flags_enum_64bit(self, enum):
        flag_type = self.get_flags_type_from_enum(enum)
        return self.is_64bit_flags(flag_type)

    def get_flags_type_from_enum(self, enum):
        if enum in self.enum_bits_to_flag:
            return self.enum_bits_to_flag[enum]

        # If we don't already have one picked out, determine it
        result = enum.find('FlagBits')

        # If we have a FlagBits type, strip off that, and save the extension
        if result > 0:
            trimmed_enum = enum[:result + 4]
            extension = enum[result + 8:]

            # Add an s toe the type plus add back any extension
            flag_type = trimmed_enum + 's' + extension

            if flag_type in self.flags_types:
                if flag_type not in self.enum_bits_to_flag:
                    self.enum_bits_to_flag[enum] = flag_type
                if flag_type not in self.flags_to_enum_bits:
                    self.flags_to_enum_bits[flag_type] = enum

            return flag_type
        else:
            return None

    def get_enum_from_flags_type(self, flag):
        if flag in self.flags_to_enum_bits:
            return self.flags_to_enum_bits[flag]

        enum = re.sub('FlagBit', '', flag)
        if enum in self.enum_names:
            return enum
        else:
            return None

    def is_has_specific_key_word_in_type(self, value, key_word):
        if key_word in value.base_type:
            return True

        values = self.feature_struct_members.get(value.base_type)
        if values:
            for value in values:
                return self.is_has_specific_key_word_in_type(value, key_word)
        return False

    def is_function_ptr(self, base_type):
        """Check for function pointer type."""
        if (base_type[:4] == 'PFN_') or (base_type[-4:] == 'Func'):
            return True
        return False

    def is_array_len(self, name, values):
        """Determine if the value name specifies an array length."""
        for value in values:
            if name == value.array_length:
                return True
        return False

    def get_pointer_count(self, full_type):
        """Return the number of '*' in a type declaration."""
        return full_type.count('*')

    def is_input_pointer(self, value):
        """Determine if a pointer parameter is an input parameter."""
        if 'const' in value.full_type:
            # Khronos APIs seems to follow a pattern where input pointers will be const and output pointers will not be const.
            return True
        elif value.platform_base_type and value.base_type == 'void' and value.pointer_count == 1:
            # For some extensions, platform specific handles are mapped to the 'void*' type without a const qualifier,
            # but need to be treated as an input (eg. if HANDLE is mapped to void*, it should not be treated as an output).
            return True
        return False

    def is_output_parameter(self, value):
        """Determine if a parameter is an output parameter."""
        # Check for an output pointer/array or an in-out pointer.
        if (
            (value.is_pointer or value.is_array)
            and not self.is_input_pointer(value)
        ):
            return True
        return False

    def is_pool_allocation(self, command):
        """Method may be overridden"""
        return False

    def get_pool_allocation_type(self, value):
        """Method may be overridden"""
        return None

    def get_array_len(self, param):
        """Retrieve the length of an array defined by a <param> or <member> element."""
        result = None
        len = param.attrib.get('len')
        if len:
            # Check for a string or array of strings
            if 'null-terminated' in len:
                if len == 'null-terminated':
                    paramname = param.find('name')
                    if (paramname.tail is not None) and ('[' in paramname.tail):
                        paramenumsizes = param.findall('enum')
                        for paramenumsize in paramenumsizes:
                            # If there is more than one we'll pick the last one. But current vk.xml file doesn't have an instance with more than one.
                            result = paramenumsize.text
                else:
                    # For string arrays, 'len' can look like 'count,null-terminated', indicating that we have an array of null terminated
                    # strings.  We strip the null-terminated substring from the 'len' field and only return the parameter specifying the string count.
                    result = len.split(',')[0]
            else:
                # A static array (a bracketed extent after the name) may also carry a 'len' attribute naming
                # the sibling that holds the number of meaningful elements, e.g.
                #   <member len="memoryTypeCount">VkMemoryType memoryTypes[VK_MAX_MEMORY_TYPES]
                # In that case the registry's 'len' is the array length; the bracketed capacity is
                # reported separately by the caller (see array_capacity).
                result = len
            if result:
                result = str(result).replace('::', '->')
        elif self.is_static_array(param):
            # A static array with no 'len': every element is meaningful, so the length is the capacity.
            result = self.get_static_array_capacity(param)
        return result

    def is_static_array(self, param):
        """Check for a static array."""
        name = param.find('name')
        if (name.tail is not None) and ('[' in name.tail):
            return True
        return False

    def get_static_array_capacity(self, param):
        """Retrieve the bracketed capacity of a static array, ignoring any 'len' attribute."""
        result = None
        paramname = param.find('name')
        paramenumsizes = param.findall('enum')
        if paramenumsizes:
            result = ', '.join(paramenumsize.text for paramenumsize in paramenumsizes)
        else:
            result = ', '.join(paramname.tail[1:-1].split(']['))
        return result

    def needs_length_cast_to_size_t(self, type):
        api_data = self.get_api_data()
        if api_data:
            return type in api_data.length_cast_to_size_t
        return False

    def is_struct_black_listed(self, typename):
        """Determines if a struct with the specified typename is blacklisted."""
        if typename in self.STRUCT_BLACKLIST:
            return True
        return False

    def is_cmd_black_listed(self, name):
        """Determines if a function with the specified typename is blacklisted."""
        if name in self.APICALL_BLACKLIST:
            return True
        if 'Decoder' in self.__class__.__name__ and name in self.APICALL_DECODER_BLACKLIST:
            return True
        if 'Encoder' in self.__class__.__name__ and name in self.APICALL_ENCODER_BLACKLIST:
            return True
        return False

    def is_method_black_listed(self, class_name, method_name=None):
        """Determines if a method call with the specified typename is blacklisted."""
        combined_name = class_name
        if method_name:
            combined_name += '_' + method_name
        if combined_name in self.METHODCALL_BLACKLIST:
            return True
        return False

    def get_all_filtered_struct_names(self):
        """Retrieves a filtered list of keys from self.all_struct_members with blacklisted items removed."""
        return [
            key for key in self.all_struct_members
            if not self.is_struct_black_listed(key)
        ]

    def get_filtered_struct_names(self):
        """Retrieves a filtered list of keys from self.feature_struct_members with blacklisted items removed."""
        return [
            key for key in self.feature_struct_members
            if not self.is_struct_black_listed(key)
        ]

    # Commands that write a VkImage parameter or struct member whose name does not begin with "dst",
    # mapped to that name.
    IMAGE_WRITE_NAME_OVERRIDES = {
        'vkCmdClearColorImage': 'image',
        'vkCmdClearDepthStencilImage': 'image',
        'vkCmdCopyMemoryToImageKHR': 'image',
    }

    def get_image_write_params(self, command):
        """Retrieves the images that a command buffer command writes, derived from the registry.

        A VkImage whose parameter or struct member name begins with "dst" is the destination
        of a copy or write. IMAGE_WRITE_NAME_OVERRIDES lists the writes that are named otherwise.
        Commands that do not record into a command buffer, such as the host image copies, are
        not included.
        """
        values = self.all_cmd_params[command][2]
        if not values or values[0].base_type != 'VkCommandBuffer':
            return []

        override_name = self.IMAGE_WRITE_NAME_OVERRIDES.get(command)

        def is_write(name):
            return name.startswith('dst') or name == override_name

        writes = []
        for value in values:
            if value.base_type == 'VkImage':
                if is_write(value.name) and not value.is_array:
                    writes.append((value, None))
            elif value.base_type in self.all_struct_members:
                for member in self.all_struct_members[value.base_type]:
                    if (member.base_type == 'VkImage' and is_write(member.name)
                            and not member.is_array):
                        writes.append((value, member.name))
        return writes

    def get_all_filtered_cmd_names(self):
        """Retrieves a filtered list of keys from self.all_cmd_params with blacklisted items removed."""
        return [
            key for key in self.all_cmd_params
            if not self.is_cmd_black_listed(key)
        ]

    def get_filtered_cmd_names(self):
        """Retrieves a filtered list of keys from self.feature_cmd_params with blacklisted items removed."""
        return [
            key for key in self.feature_cmd_params
            if not self.is_cmd_black_listed(key)
        ]

    def is_manually_generated_cmd_name(self, command):
        """Determines if a command is in the list of manually generated command names."""
        return command in self.MANUALLY_GENERATED_COMMANDS

    def clean_type_define(self, full_type):
        """Default to identity function, base classes may override."""
        return full_type

    def get_generic_struct_handle_type_value(self, struct_name, member_name):
        """For a struct member that contains a generic handle value, retrieve the struct member
        containing an enum value defining the specific handle type.  Generic handles have an
        integer type such as uint64_t, with an associated enum value defining the specific
        type.
        """
        if struct_name in self.GENERIC_HANDLE_STRUCTS:
            struct_entry = self.GENERIC_HANDLE_STRUCTS[struct_name]
            if member_name in struct_entry:
                return struct_entry[member_name]
        return None

    def get_generic_cmd_handle_type_value(self, cmd_name, param_name):
        """For an API call parameter that contains a generic handle value, retrieve the parameter
        containing an enum value defining the specific handle type.  Generic handles have an
        integer type such as uint64_t, with an associated enum value defining the specific
        type.
        """
        if cmd_name in self.GENERIC_HANDLE_APICALLS:
            cmd_entry = self.GENERIC_HANDLE_APICALLS[cmd_name]
            if param_name in cmd_entry:
                return cmd_entry[param_name]
        return None

    def is_generic_struct_handle_value(self, struct_name, member_name):
        """Determine if a struct member contains a generic handle value.  Generic handles have an
        integer type such as uint64_t, with an associated enum value defining the specific
        type.
        """
        if self.get_generic_struct_handle_type_value(struct_name, member_name):
            return True
        return False

    def is_generic_cmd_handle_value(self, cmd_name, param_name):
        """Determine if an API call parameter contains a generic handle value.  Generic handles have an
        integer type such as uint64_t, with an associated enum value defining the specific
        type.
        """
        if self.get_generic_cmd_handle_type_value(cmd_name, param_name):
            return True
        return False

    def indent(self, value, spaces):
        """Indent all lines in a string.
        value - String to indent.
        spaces - Number of spaces to indent.
        """
        prefix = ' ' * spaces
        return '\n'.join([prefix + v if v else v for v in value.split('\n')])

    def make_unique_list(self, in_list):
        """Return a copy of in_list with duplicates removed, preserving order."""
        out_list = []
        for value in in_list:
            if value not in out_list:
                out_list.append(value)
        return out_list

    def make_arg_list(self, values):
        """Create a string containing a comma separated argument list from a list of ValueInfo values.
        values - List of ValueInfo objects providing the parameter names for the argument list.
        """
        return ', '.join([value.name for value in values])

    def make_aligned_param_decl(
        self, param_type, param_name, indent_column, align_column
    ):
        """make_aligned_param_decl - return an indented parameter declaration string with the parameter
        name aligned to the specified column.
        """
        param_decl = ' ' * indent_column
        param_decl += param_type

        if align_column:
            param_decl = param_decl.ljust(align_column - 1)

        param_decl += ' '
        param_decl += param_name

        return param_decl

    def make_invocation_type_name(self, base_type):
        """Convert a type name to a string to be used as part of an encoder/decoder function/method name."""
        if self.is_struct(base_type):
            return base_type
        elif self.is_handle(base_type):
            return self.get_api_prefix_from_type(base_type) + 'Handle'
        elif self.is_flags(base_type):
            return self.flags_types[base_type][2:]
        elif self.is_enum(base_type):
            return 'Enum'
        elif base_type == 'wchar_t':
            return 'WString'
        elif base_type == 'char':
            return 'String'
        elif self.is_function_ptr(base_type):
            return 'FunctionPtr'
        elif base_type == 'size_t':
            return 'SizeT'
        elif base_type == 'int':
            # Extensions use the int type when dealing with file descriptors
            return 'Int32'
        elif base_type.endswith('_t'):
            if base_type[0] == 'u':
                # For unsigned types, capitalize the first two characters.
                return base_type[0].upper() + base_type[1].upper(
                ) + base_type[2:-2]
            else:
                return base_type[:-2].title()
        elif base_type[0].islower():
            return base_type.title()

        return base_type

    def add_remaining_base_types(self, name, type_info):
        """ Override for API specific base_type handling"""
        self.base_types[name] = type_info

    def genType(self, typeinfo, name, alias, protect=None):
        """Method override. Type generation."""
        OutputGenerator.genType(self, typeinfo, name, alias)
        type_elem = typeinfo.elem
        # If the type is a struct type, traverse the imbedded <member> tags
        # generating a structure. Otherwise, emit the tag text.
        category = type_elem.get('category')
        if (category == 'struct' or category == 'union'):
            self.struct_names.add(name)
            # Skip code generation for union encode/decode functions.
            if category == 'struct':
                self.genStruct(typeinfo, name, alias, protect)
            else:
                self.union_names.add(name)
                self.genUnion(typeinfo, name, alias)
        elif (category == 'handle'):
            self.handle_names.add(name)

            enum = type_elem.get('objtypeenum')
            if enum:
                self.handle_object_types[name] = enum

            if (
                type_elem is not None and type_elem.find('type') is not None
                and '_DEFINE_HANDLE' == type_elem.find('type').text[2:]
            ):
                self.dispatchable_handle_names.add(name)

            # Flags can have either VkFlags or VkFlags64 base type
            alias = type_elem.get('alias')
            if alias:
                self.handle_aliases[name] = alias
        elif (category == 'bitmask'):
            # Flags can have either VkFlags or VkFlags64 base type
            alias = type_elem.get('alias')
            if alias:
                # Use same base type as the alias if one exists
                self.flags_types[name] = self.flags_types[alias]
                self.flags_type_aliases[name] = alias
            else:
                # Otherwise, look for base type inside type declaration
                self.flags_types[name] = type_elem.find('type').text

                bittype = type_elem.get('requires')
                if bittype is None:
                    bittype = type_elem.get('bitvalues')
                if bittype is not None:
                    if bittype in self.enumAliases:
                        bittype = self.enumAliases[bittype]
                    self.flags_to_enum_bits[name] = bittype
                    self.enum_bits_to_flag[bittype] = name

        elif (
            (category == "basetype") and (
                type_elem.find('type') is not None
                and type_elem.find('type').text is not None
            )
        ):
            self.add_remaining_base_types(name, type_elem.find('type').text)


    def genStruct(self, typeinfo, typename, alias, protect=None):
        """Method override.
        Struct (e.g. C "struct" type) generation.
        This is a special case of the <type> tag where the contents are
        interpreted as a set of <member> tags instead of freeform C
        C type declarations. The <member> tags are just like <param>
        tags - they are a declaration of a struct or union member.
        """
        OutputGenerator.genStruct(self, typeinfo, typename, alias)
        self.process_struct(typeinfo.elem, typename, alias)

    def bubble_up_struct_has_handles(self, typename):
        """Bubble up the struct_has_handles information to
        every structure that may contain this structure.
        This is needed because sometimes we read a containing
        structure before we read the structure itself, or
        we read a structure before we read the set of
        extending structures which may include handles.
        So we need to go back and update the previously
        read structures which may have contained references
        to the containing structure."""
        # Only continue if we're supposed to process this struct
        if (
            self.is_struct_black_listed(typename)
            or self.is_base_input_structure_type(typename)
            or self.is_base_output_structure_type(typename)
        ):
            return

        for struct in self.all_struct_members:
            # If it's already listed as having a handle, just skip
            if struct in self.structs_with_handles:
                continue
            for member in self.all_struct_members[struct]:
                if member.base_type == typename:
                    self.structs_with_handles[struct] = [member]
                    if (
                        struct not in self.structs_with_handle_ptrs
                        and (member.is_pointer or member.is_array)
                    ):
                        self.structs_with_handle_ptrs.add(struct)

                    self.bubble_up_struct_has_handles(struct)

                    # Check to see if this is a child and update
                    # the parent's handle status if so.
                    for parent, child_list in self.children_structs.items():
                        if member.base_type in child_list:
                            self.gen_set_parent_has_handles(parent)

        # Unions holding this struct gain handles too, and pass them on to their parents
        for union, members in self.all_union_members.items():
            new_handles = [
                m for m in members
                if m.base_type == typename
                and m not in self.unions_with_handles.get(union, [])
            ]
            if new_handles:
                self.unions_with_handles.setdefault(union, []).extend(new_handles)
                if typename in self.structs_with_handle_ptrs or any(m.is_pointer for m in new_handles):
                    self.unions_with_handle_ptrs.add(union)
                self.bubble_up_union_has_handles(union)

    def bubble_up_union_has_handles(self, union):
        """Bubble up the unions_with_handles information to every structure that holds the union and
        switches on its selector."""
        for struct, members in self.all_struct_members.items():
            # If it's already listed as having a handle, just skip
            if struct in self.structs_with_handles or self.is_struct_black_listed(struct):
                continue
            for member in members:
                if member.base_type == union and self.is_selected_union(member):
                    self.structs_with_handles[struct] = [member]
                    if union in self.unions_with_handle_ptrs:
                        self.structs_with_handle_ptrs.add(struct)
                    self.bubble_up_struct_has_handles(struct)

    def gen_set_parent_has_handles(self, parent):
        """If a child structure has a handle, we need to update
        the parent to indicate that it to now has a handle."""
        # If it's already listed as having a handle, just skip
        if (
            parent in self.structs_with_handles
            or self.is_struct_black_listed(parent)
            or self.is_base_input_structure_type(parent)
            or self.is_base_output_structure_type(parent)
        ):
            return

        for child in self.children_structs.get(parent, []):
            # See if any of the children structures have handles
            if child in self.structs_with_handles:
                self.bubble_up_struct_has_handles(parent)
                self.structs_with_handle_ptrs.add(parent)

    def process_struct(self, element, typename, alias):
        # For structs, we ignore the alias because it is a typedef.  Not ignoring the alias
        # would produce multiple definition errors for functions with struct parameters.
        if not alias:
            members = element.findall('.//member')
            self.add_struct_members(typename, self.make_value_info(members))

            handles = []
            has_handle_pointers = False
            for count in range(0, len(self.all_struct_members[typename])):
                current_xml_member = members[count]
                current_struct_member = self.all_struct_members[typename][count]

                # If this structure has a type field, add it to the list
                # of structure types
                if (
                    current_struct_member.base_type
                    == self.get_struct_type_enum_name() and
                    current_struct_member.name == self.get_struct_type_var_name()
                ):
                    # Check for value in the XML element.
                    values = current_xml_member.attrib.get('values')
                    if values:
                        self.struct_type_names[typename] = values

                # If this is the extended struct member, and we already have this structure
                # in the list of handled structs, it means one of the structs that extends
                # this one has a handle.  So add it to the handle list
                if current_struct_member.name == self.get_extended_struct_var_name():
                    if typename in self.struct_type_names and not self.is_struct_black_listed(typename):
                        self.all_possible_extendable_structs.add(typename)
                        self.extension_structs_with_handles[typename] = True
                        self.extension_structs_with_handle_ptrs[typename] = True

                    if typename in self.all_extended_structs:
                        append_member = None
                        for extended_struct in self.all_extended_structs[typename]:
                            if extended_struct in self.structs_with_handles:
                                append_member = current_struct_member
                                if extended_struct in self.structs_with_handle_ptrs:
                                    # Have to loop through all to ensure we pick up ...pointers
                                    has_handle_pointers = True
                        if append_member:
                            handles.append(copy.deepcopy(append_member))

                # If this member is a handle, of course we have handles in this struct
                elif self.is_handle(current_struct_member.base_type):
                    handles.append(copy.deepcopy(current_struct_member))
                    if current_struct_member.is_pointer or current_struct_member.is_array:
                        has_handle_pointers = True

                # A union picked by a selector has handles if any of its members does.
                # Blacklisted parents keep their hand-written handle code.
                elif self.is_selected_union(current_struct_member) and not self.is_struct_black_listed(typename):
                    if current_struct_member.base_type in self.unions_with_handles:
                        handles.append(copy.deepcopy(current_struct_member))
                        if current_struct_member.base_type in self.unions_with_handle_ptrs:
                            has_handle_pointers = True

                # If the struct is one we already know about and it has handles, record that
                elif self.is_struct(current_struct_member.base_type):
                    if current_struct_member.base_type in self.structs_with_handles:
                        handles.append(copy.deepcopy(current_struct_member))
                        if current_struct_member.base_type in self.structs_with_handle_ptrs:
                            has_handle_pointers = True

                elif current_struct_member.base_type in self.children_structs:
                    # See if any of the children structures have handles
                    for child in self.children_structs[current_struct_member.base_type]:
                        if child in self.structs_with_handles:
                            handles.append(copy.deepcopy(current_struct_member))
                            break

            if len(handles) > 0:
                if typename in self.structs_with_handles:
                    for handle in handles:
                        # Only add the handles if it is not already listed in the
                        # list of structure handles
                        if typename not in self.structs_with_handles[
                            typename]:
                            self.structs_with_handles[typename].append(
                                handle
                            )
                else:
                    self.structs_with_handles[typename] = handles
                self.bubble_up_struct_has_handles(typename)

            # If this struct has a parent name, keep track of all
            # the parents and their children
            parent_name = element.get('parentstruct')
            if parent_name:
                # If it doesn't already appear in the list of parents,
                # add an entry for it.
                self.children_structs.setdefault(parent_name,[]).append(typename)

                # If this has handles, but the parent is already present
                # and not listed as having handles, update the parent
                if len(handles) > 0:
                    self.gen_set_parent_has_handles(parent_name)

            # If this struct extends another struct, save that info
            extended_struct = element.get('structextends')
            extended_struct_list =  extended_struct.split(",") if extended_struct else []

            ext_var_name = self.get_extended_struct_var_name()

            for ext_struct in extended_struct_list:
                self.add_extended_structs(ext_struct, typename)

                # If this struct has handles, check the extended struct (or structs) and set
                # their extended struct field to having handles.
                if len(handles) > 0 and  ext_struct in self.all_struct_members:
                    ext_member = self.get_named_member(self.all_struct_members[ext_struct], ext_var_name)
                    ext_added_ext = self.get_named_member(self.structs_with_handles.get(ext_struct), ext_var_name)
                    if ext_member and not ext_added_ext:
                        # If this member is not in the list of struct handles,
                        # add it to the list and put it at the beginning
                        self.structs_with_handles.setdefault(ext_struct, []).insert(0,ext_member)
                        if has_handle_pointers:
                            self.structs_with_handle_ptrs.add(ext_struct)
                        self.bubble_up_struct_has_handles(ext_struct)

            if has_handle_pointers:
                self.structs_with_handle_ptrs.add(typename)

        else:
            self.add_struct_alias(typename, alias)

    def add_extended_structs(self, name, extended):
        self.all_extended_structs.setdefault(name,[]).append(extended)

    def add_struct_alias(self, name, alias):
        if name not in self.all_struct_aliases:
            self.all_struct_aliases[name] = alias

        if name not in self.feature_struct_aliases:
            self.feature_struct_aliases[name] = alias

    def add_struct_members(self, name, value_info):
        if name not in self.all_struct_members:
            self.all_struct_members[name] = value_info

        if name not in self.feature_struct_members:
            self.feature_struct_members[name] = value_info

    def get_or_create_structs_with_null_pnexts(self):
        """Returns the list of structs that must have null pNext pointers."""
        if self.structs_with_null_pnexts is None:
            self.structs_with_null_pnexts = self.struct_names.copy()
            # The keys in validextensionstructs are base structures that can be extended by structures found in the values.
            for struct_extended, extension_structs in self.registry.validextensionstructs.items():
                self.structs_with_null_pnexts.discard(struct_extended)
                # The extension structs can appear in any order in the pNext chain, therefore they won't have a mandated
                # NULL pNext value as well.
                for extension_struct in extension_structs:
                    self.structs_with_null_pnexts.discard(extension_struct)
        return self.structs_with_null_pnexts

    def must_extended_struct_be_null(self, struct_name):
        """Determine if a struct must have a null pNext pointer."""
        return struct_name in self.get_or_create_structs_with_null_pnexts()

    FIXED_LAYOUT_UNIONS = []
    UNION_SELECTION_ADDITIONS = {}

    def is_selected_union(self, value):
        """True if value is a union member whose active member is picked by a selector, and code
        generation switches on that selector."""
        if not value.selector or value.base_type in self.FIXED_LAYOUT_UNIONS:
            return False
        members = self.all_union_members.get(value.base_type)
        return bool(members) and all(m.selection for m in members)

    def make_union_switch(self, selector, value, make_case, indent='    '):
        """Emit a switch on selector with one case group per member of the union value.
        make_case(member) returns the lines for the active member, without indentation, or None to leave
        the member to the default case."""
        body = f'{indent}switch ({selector})\n'
        body += f'{indent}{{\n'
        for member in self.all_union_members[value.base_type]:
            lines = make_case(member)
            if lines is None:
                continue
            for selection in member.selection:
                body += f'{indent}    case {selection}:\n'
            body += f'{indent}    {{\n'
            for line in lines:
                body += f'{indent}        {line}\n' if line else '\n'
            body += f'{indent}        break;\n'
            body += f'{indent}    }}\n'
        body += f'{indent}    default:\n'
        body += f'{indent}        break;\n'
        body += f'{indent}}}\n'
        return body

    def retarget_union_member_code(self, code, value, member):
        """Rewrite code made for member as if it were a struct member, so that it reaches the member
        through the union value in both the decoded wrapper and the struct. Returns unindented lines."""
        code = re.sub(
            rf'\bwrapper->{member.name}\b', f'wrapper->{value.name}->{member.name}', code
        )
        code = re.sub(rf'\bvalue->{member.name}\b', f'value->{value.name}.{member.name}', code)
        return [line.strip() for line in code.strip('\n').splitlines()]

    def genUnion(self, typeinfo, typename, alias):
        """Method override.
        Union (e.g. C "union" type) generation.
        This is a special case of the <type> tag where the contents are
        interpreted as a set of <member> tags instead of freeform C
        C type declarations. The <member> tags are just like <param>
        tags - they are a declaration of a struct or union member.
        """
        self.process_union(typeinfo.elem, typename, alias)

    def process_union(self, element, typename, alias):
        # For unions, we ignore the alias because it is a typedef.  Not ignoring the alias
        # would produce multiple definition errors for functions with union parameters.
        if not alias:
            if typename not in self.feature_union_members:
                members = self.make_value_info(element.findall('.//member'))
                for member in members:
                    member.selection += self.UNION_SELECTION_ADDITIONS.get((typename, member.name), [])
                self.add_union_members(typename, members)
        else:
            if typename not in self.all_union_aliases:
                self.add_union_alias(typename, alias)

    def add_union_alias(self, name, alias):
        self.all_union_aliases[name] = alias
        self.feature_union_aliases[name] = alias

    def add_union_members(self, name, value_info):
        self.all_union_members[name] = value_info
        self.feature_union_members[name] = value_info

        handles = [
            m for m in value_info
            if self.is_handle(m.base_type) or m.base_type in self.structs_with_handles
        ]
        if handles:
            self.unions_with_handles[name] = handles
            if any(m.is_pointer or m.base_type in self.structs_with_handle_ptrs for m in handles):
                self.unions_with_handle_ptrs.add(name)

    def genGroup(self, groupinfo, group_name, alias, protect=None):
        """Method override.
        Group (e.g. C "enum" type) generation.
        These are concatenated together with other types.
        """
        OutputGenerator.genGroup(self, groupinfo, group_name, alias)
        if group_name not in self.enum_names:
            self.enum_names.add(group_name)
            if not alias:
                enumerants = dict()
                for elem in groupinfo.elem:
                    supported = elem.get('supported')
                    is_supported = False
                    if not supported:
                        is_supported = True
                    else:
                        supported_list = supported.split(",")
                        for e in supported_list:
                            if e in self.SUPPORTED_SUBSETS:
                                is_supported = True
                                break
                    if is_supported:
                        name = elem.get('name')
                        if name and not elem.get('alias'):
                            enumerants[name] = elem.get('value')
                self.enumEnumerants[group_name] = enumerants
            else:
                self.enumAliases[group_name] = alias

    def genEnum(self, enuminfo, name, alias, protect=None):
        """Method override.
        Enumerant generation
        <enum> tags may specify their values in several ways, but are usually
        just integers.
        """
        OutputGenerator.genEnum(self, enuminfo, name, alias)

    def genCmd(self, cmdinfo, name, alias, protect=None):
        """Method override. Command generation."""
        OutputGenerator.genCmd(self, cmdinfo, name, alias)

        # Create the declaration for the function prototype
        proto = cmdinfo.elem.find('proto')
        proto_decl = self.genOpts.apicall + noneStr(proto.text)
        for elem in proto:
            text = noneStr(elem.text)
            tail = noneStr(elem.tail)
            if (elem.tag == 'name'):
                proto_decl += self.makeProtoName(text, tail)
            else:
                proto_decl += text + tail

        return_type = noneStr(proto.text
                                ) + noneStr(proto.find('type').text)

        self.add_command_params(name, return_type, proto_decl,
            self.make_value_info(cmdinfo.elem.findall('param')))

    def add_command_params(self, name, return_type, proto_decl, value_info):
        # TODO: Define a class or namedtuple for the dictionary entry
        self.all_cmd_params[name] = (return_type, proto_decl, value_info)
        self.feature_cmd_params[name] = (return_type, proto_decl, value_info)

    def make_value_info(self, params):
        """Generate a list of ValueInfo objects from a list of <param> or <member> tags
         params - list of <param> or <member> tags to process
        """
        values = []
        for param in params:
            # Get name
            elem = param.find('name')
            name = noneStr(elem.text)
            name_tail = noneStr(elem.tail)

            # Get type info
            elem = param.find('type')
            base_type = noneStr(elem.text)
            full_type = (noneStr(param.text) + base_type
                         + noneStr(elem.tail)).strip()

            # Check for platform specific type definitions that need to be converted to a recognized trace format type.
            platform_base_type = None
            platform_full_type = None
            if base_type in self.PLATFORM_TYPES:
                type_info = self.PLATFORM_TYPES[base_type]
                platform_base_type = base_type
                platform_full_type = full_type
                full_type = full_type.replace(
                    base_type, type_info['replaceWith']
                )
                base_type = type_info['baseType']

            is_optional = False
            if 'optional' in param.attrib:
                is_optional = param.attrib.get('optional').lower() == 'true'

            # Get array length, always use altlen when available to avoid parsing latexmath
            if 'altlen' in param.attrib:
                array_length = param.attrib.get('altlen')
            else:
                array_length = self.get_array_len(param)

            # For a static array, array_length is the registry 'len' (the number of meaningful elements,
            # e.g. memoryTypeCount) when the registry states one and the bracketed capacity otherwise, while
            # array_capacity is always the bracketed capacity (e.g. VK_MAX_MEMORY_TYPES).
            array_capacity = None
            if self.is_static_array(param):
                array_capacity = self.get_static_array_capacity(param)

            array_dimension = 0
            if array_length:
                array_length_list = array_length.split(',')
                if array_length_list:
                    array_dimension = len(array_length_list)

            # Get bitfield width
            bitfield_width = None
            if ':' in name_tail:
                bitfield_width = name_tail

            selection = param.attrib.get('selection')

            values.append(
                ValueInfo(
                    name=name,
                    base_type=base_type,
                    full_type=full_type,
                    pointer_count=self.get_pointer_count(full_type),
                    array_length=array_length,
                    array_capacity=array_capacity,
                    array_dimension=array_dimension,
                    platform_base_type=platform_base_type,
                    platform_full_type=platform_full_type,
                    bitfield_width=bitfield_width,
                    is_optional=is_optional,
                    prefix=self.get_param_prefix(),
                    op=self.get_param_accessor(),
                    selector=param.attrib.get('selector'),
                    selection=selection.split(',') if selection else None
                )
            )

        # Link array values to their corresponding length values
        for array_value in [v for v in values if v.array_length]:
            for v in values:
                if re.search(
                    r'\b{}\b'.format(v.name), array_value.array_length
                ):
                    array_value.array_length_value = v
                    break

        return values

    def get_api_data(self):
        for api_data in self.valid_khronos_supported_api_data:
            if api_data.api_name.lower() == self.genOpts.apiname.lower():
                return api_data
        return None

    def get_api_data_from_type(self, type):
        if type:
            for api_data in self.valid_khronos_supported_api_data:
                if type.startswith(api_data.type_prefix):
                    return api_data
        return None

    def is_base_input_structure_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if (type.startswith(api_data.type_prefix) and
                type == api_data.base_in_struct):
                return True
        return False

    def is_base_output_structure_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if (type.startswith(api_data.type_prefix) and
                type == api_data.base_out_struct):
                return True
        return False

    def is_boolean_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if (type == api_data.boolean_type):
                return True
        return False

    def get_base_input_structure_name(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.base_in_struct
        return ''

    def get_base_output_structure_name(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.base_out_struct
        return ''

    def get_struct_type_enum_name(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.struct_type_enum
        return ''

    def get_struct_type_var_name(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.struct_type_variable
        return ''

    def get_struct_type_func_prefix(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.struct_type_func_prefix
        return ''

    def get_extended_struct_var_name(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.extended_struct_variable
        return ''

    def get_extended_struct_func_prefix(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.extended_struct_func_prefix
        return ''

    def get_extended_struct_node_prefix(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.extended_struct_node_prefix
        return ''

    def get_wrapper_prefix(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.wrapper_prefix
        return ''

    def get_wrapper_prefix_from_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if type.startswith(api_data.type_prefix):
                return api_data.wrapper_prefix
        return self.get_wrapper_prefix()

    def get_wrapper_prefix_from_command(self, cmd):
        for api_data in self.valid_khronos_supported_api_data:
            if cmd.startswith(api_data.command_prefix):
                return api_data.wrapper_prefix
        return self.get_wrapper_prefix()

    def get_api_prefix(self):
        api_data = self.get_api_data()
        if api_data is not None:
            return api_data.api_class_prefix
        return 'Khronos'

    def get_api_prefix_from_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if type.startswith(api_data.type_prefix):
                return api_data.api_class_prefix
        return self.get_api_prefix()

    def get_api_struct_prefix_from_type(self, type):
        for api_data in self.valid_khronos_supported_api_data:
            if type.startswith(api_data.type_prefix):
                return api_data.type_prefix
        return self.get_api_prefix()

    def get_api_prefix_from_command(self, cmd):
        for api_data in self.valid_khronos_supported_api_data:
            if cmd.startswith(api_data.command_prefix):
                return api_data.api_class_prefix
        return self.get_api_prefix()

    def get_default_handle_atom_value(self, base_type=None):
        api_data = None
        if (base_type) :
            api_data=self.get_api_data_from_type(base_type)
            if base_type in api_data.default_value_for_type:
                return api_data.default_value_for_type[base_type]
            elif self.is_atom(base_type):
                return api_data.default_value_for_type['XR_DEFINE_ATOM']
            elif self.is_opaque(base_type):
                return api_data.default_value_for_type['XR_DEFINE_OPAQUE_64']
        else:
            api_data = self.get_api_data()

        return api_data.default_handle_atom_value

    def get_atom_encode_text(self, type_name):
        return type_name

    def get_opaque_encode_text(self, type_name):
        return type_name

    def is_extended_struct_definition(self, value):
        if (value.name == self.get_extended_struct_var_name() and
            value.base_type == 'void' and
            value.is_pointer):
            return True
        return False

    def is_instance_type(self, typename):
        ''' May be overidden. '''
        api_data = self.get_api_data()
        if typename == api_data.instance_type:
            return True
        return False

    def is_core_type(self, typename):
        '''
        Is this either an instance or device (if supported) type?
        May be overidden.
        '''
        api_data = self.get_api_data()
        if (
            typename == api_data.instance_type
            or (api_data.has_device and typename == api_data.device_type)
        ):
            return True
        return False

    def is_core_create_command(self, command_name, count_layer_func = False):
        '''
        Is this either an instance or device (if supported) creation command?
        May be overidden.
        '''
        api_data = self.get_api_data()
        if (
            len(command_name) > 0 and (
                command_name == api_data.create_instance_app_func
                or (count_layer_func and command_name == api_data.create_instance_layer_func) or (
                    api_data.has_device
                    and command_name == api_data.create_device_func
                )
            )
        ):
            return True
        return False

    def is_core_destroy_command(self, command_name):
        '''
        Is this either an instance or device (if supported) destruction command?
        May be overidden.
        '''
        api_data = self.get_api_data()
        if (
            command_name == api_data.destroy_instance_func or (
                api_data.has_device
                and command_name == api_data.destroy_device_func
            )
        ):
            return True
        return False

    def make_simple_var_name(self, type_name):
        lower_type = re.sub('([a-z0-9])([A-Z])', r'\1_\2', type_name).lower()

        for api_data in self.valid_khronos_supported_api_data:
            lower_prefix = api_data.type_prefix.lower() + '_'
            if lower_type.startswith(lower_prefix):
                lower_type = lower_type.lstrip(lower_prefix)
                break

        return lower_type

    def generate_child_struct_switch_statement(
        self, parent_struct, value, initial_indent, switch_expression,
        fn_emit_default, fn_emit_case
    ):
        """ Parent structs are abstract, need to case to specific child struct based on type """
        indent = '    '
        indent1 = initial_indent
        indent2 = indent1 + indent
        indent3 = indent2 + indent
        body = ''
        body += f'{indent1}// Cast and call the appropriate encoder based on the structure type\n'
        body += f'{indent1}switch({switch_expression})\n'

        body += f'{indent1}{{\n'
        body += f'{indent2}default:\n'
        body += f'{indent2}{{\n'
        body += '\n'.join(
            [indent3 + line for line in fn_emit_default(parent_struct, value)]
        )
        body += f'\n{indent2}}}\n'

        for child_struct in self.children_structs[parent_struct]:
            struct_type_name = self.struct_type_names[child_struct]
            body += f'{indent2}case {struct_type_name}:\n'
            body += f'{indent2}{{\n'
            body += '\n'.join(
                [
                    indent3 + line for line in fn_emit_case(
                        parent_struct, child_struct, struct_type_name, value
                    )
                ]
            )
            body += f'\n{indent2}}}\n'

        body += f'{indent1}}}\n'
        return body

    def check_struct_next_handles(self, typename):
        """Determines if the specified struct type can reference extension structs (e.g next, pNext) that contain handles."""
        found_handles = False
        found_handle_ptrs = False
        valid_extension_structs = self.registry.validextensionstructs.get(
            typename
        )
        if valid_extension_structs:
            # Need to search the XML tree for extension structures that have not been processed yet.
            for struct_name in valid_extension_structs:
                # Check for cached results from a previous check for this struct
                if struct_name in self.extension_structs_with_handles:
                    if self.extension_structs_with_handles[struct_name]:
                        found_handles = True
                    if self.extension_structs_with_handle_ptrs[struct_name]:
                        found_handle_ptrs = True
                else:
                    # If a pre-existing result was not found, check the XML registry for the struct
                    has_handles = False
                    hasHandlePtrs = False
                    type_info = self.registry.lookupElementInfo(
                        struct_name, self.registry.typedict
                    )
                    if type_info:
                        member_infos = [
                            member for member in
                            type_info.elem.findall('.//member/type')
                        ]
                        if member_infos:
                            for member_info in member_infos:
                                found = self.registry.tree.find(
                                    "types/type/[name='" + member_info.text
                                    + "'][@category='handle']"
                                )
                                if found:
                                    has_handles = True
                                    self.extension_structs_with_handles[
                                        struct_name] = True
                                    if member_info.tail and (
                                        '*' in member_info.tail
                                    ):
                                        self.extension_structs_with_handle_ptrs[
                                            struct_name] = True
                                        hasHandlePtrs = True
                                    else:
                                        self.extension_structs_with_handle_ptrs[
                                            struct_name] = False

                    if has_handles:
                        found_handles = True
                        if hasHandlePtrs:
                            found_handle_ptrs = True
                    else:
                        self.extension_structs_with_handles[struct_name
                                                            ] = False
                        self.extension_structs_with_handle_ptrs[struct_name
                                                                ] = False

        return found_handles, found_handle_ptrs

    def check_struct_member_handles(
        self,
        typename,
        structs_with_handles,
        structs_with_handle_ptrs=None,
        ignore_output=False,
        structs_with_map_data=None,
        extra_types=None
    ):
        """Determines if the specified struct type contains members that have a handle type or are structs that contain handles.
        Structs with member handles are added to a dictionary, where the key is the structure type and the value is a list of the handle members.
        An optional list of structure types that contain handle members with pointer types may also be generated.
        """
        handles = []
        has_handle_pointer = False
        map_data = []
        extended_struct_var = self.get_extended_struct_var_name()
        for value in self.feature_struct_members[typename]:
            if self.is_handle_like(value.base_type) or (
                extra_types and value.base_type in extra_types
            ):
                # The member is a handle.
                handles.append(value)
                if (
                    (structs_with_handle_ptrs is not None)
                    and (value.is_pointer or value.is_array)
                ):
                    has_handle_pointer = True
            elif self.is_struct(value.base_type) and (
                (value.base_type in structs_with_handles) and
                ((not ignore_output) or (not '_Out_' in value.full_type))
            ):
                # The member is a struct that contains a handle.
                handles.append(value)
                if (
                    (structs_with_handle_ptrs is not None)
                    and (value.name in structs_with_handle_ptrs)
                ):
                    has_handle_pointer = True
            elif self.is_union(value.base_type):
                # Check the anonymous union for objects.
                union_members = self.get_union_members(value.base_type)
                for union_info in union_members:
                    if self.is_struct(
                        union_info.base_type
                    ) and (union_info.base_type in structs_with_handles):
                        handles.append(value)
                        has_handle_pointer = True
                    elif union_info.base_type in self.source_dict['class_dict'
                                                                  ]:
                        handles.append(value)
                        has_handle_pointer = True
                    elif union_info.base_type in self.MAP_STRUCT_TYPE:
                        if (structs_with_map_data is not None):
                            map_data.append(value)
            elif (extended_struct_var in value.name):
                # The extended struct chain may include a struct with handles.
                has_next_handles, has_next_handle_ptrs = self.check_struct_next_handles(
                    typename
                )
                if has_next_handles:
                    handles.append(value)
                    if (
                        structs_with_handle_ptrs is not None
                    ) and has_next_handle_ptrs:
                        has_handle_pointer = True

            if (structs_with_map_data is not None) and (
                (value.base_type in self.MAP_STRUCT_TYPE) or
                (value.base_type in structs_with_map_data)
            ):
                map_data.append(value)

        if map_data:
            structs_with_map_data[typename] = map_data

        if handles:
            # Process the list of struct members a second time to check for
            # members with the same type as the struct.  The current struct
            # type has not been added to the table of structs with handles
            # yet, so we must check the struct members a second time, looking
            # for members with the struct type, now that we know the current
            # struct type contains members that are handles/objects.  Any
            # struct members that have the same type as the struct must be
            # added to the handle member list.
            for value in self.feature_struct_members[typename]:
                if (value.base_type == typename) and (
                    (not ignore_output) or (not '_Out_' in value.full_type)
                ):
                    handles.append(value)

            structs_with_handles[typename] = handles
            if (structs_with_handle_ptrs is not None) and has_handle_pointer:
                structs_with_handle_ptrs.append(typename)
            return True
        return False

    def make_decoded_param_type(self, value):
        """Create a type to use for a decoded parameter, using the decoder wrapper types for pointers."""
        type_name = value.base_type

        if (
            self.is_struct(type_name) and type_name in self.all_struct_aliases
        ):
            type_name = self.all_struct_aliases[type_name]


        # is_pointer will be False for static arrays.
        if value.is_pointer or value.is_array:
            count = value.pointer_count

            if self.is_struct(type_name):
                if count > 1:
                    type_name = 'StructPointerDecoder<Decoded_{}*>'.format(
                        type_name
                    )
                else:
                    type_name = 'StructPointerDecoder<Decoded_{}>'.format(
                        type_name
                    )
            elif type_name == 'wchar_t':
                if count > 1:
                    type_name = 'WStringArrayDecoder'
                else:
                    type_name = 'WStringDecoder'
            elif type_name == 'char':
                if count > 1:
                    type_name = 'StringArrayDecoder'
                else:
                    type_name = 'StringDecoder'
            elif type_name == 'void':
                if value.is_array:
                    # If this was an array (void*) it was encoded as an array of bytes.
                    type_name = 'PointerDecoder<uint8_t>'
                elif count > 1:
                    # If this was a pointer to a pointer to an unknown object (void**), it was encoded as a pointer to a 64-bit address value.
                    # So, we specify uint64_t as the decode type and void* as the type to be used for Vulkan API call output parameters.
                    type_name = 'PointerDecoder<uint64_t, void*>'
                else:
                    # If this was a pointer to an unknown object (void*), it was encoded as a 64-bit address value.
                    type_name = 'uint64_t'
            elif self.is_handle_like(type_name):
                type_name = 'HandlePointerDecoder<{}>'.format(type_name)
            else:
                if count > 1:
                    type_name = 'PointerDecoder<{}*>'.format(type_name)
                else:
                    type_name = 'PointerDecoder<{}>'.format(type_name)
        elif self.is_function_ptr(type_name):
            # Function pointers are encoded as a 64-bit address value.
            type_name = 'uint64_t'
        elif self.is_struct(type_name):
            type_name = 'Decoded_{}'.format(type_name)
        elif self.is_handle_like(type_name):
            type_name = 'format::HandleId'
        else:
            type_name = '{}'.format(type_name)

        return type_name

    def make_consumer_func_decl(self, return_type, name, values):
        """make_consumer_decl - return API Call Consumer class member function declaration.
        Generate API Call Consumer class member function declaration.
        """
        param_decls = []
        param_decl = self.make_aligned_param_decl(
            'const ApiCallInfo&', 'call_info', self.INDENT_SIZE,
            self.genOpts.align_func_param
        )
        param_decls.append(param_decl)

        param_decls.extend(self.make_param_decls(return_type, name, values))

        if param_decls:
            return 'void {}(\n{})'.format(name, ',\n'.join(param_decls))

        return 'void {}()'.format(name)

    def make_param_decls(self, return_type, name, values):
        """make_param_decls - return list of parameter declarations for an API call consumer function."""
        param_decls = []

        if return_type != 'void':
            param_decl = self.make_aligned_param_decl(
                return_type, 'returnValue', self.INDENT_SIZE,
                self.genOpts.align_func_param
            )
            param_decls.append(param_decl)

        for value in values:
            param_type = self.make_decoded_param_type(value)

            if 'Decoder' in param_type:
                param_type = '{}*'.format(param_type)

            param_decl = self.make_aligned_param_decl(
                param_type, value.name, self.INDENT_SIZE,
                self.genOpts.align_func_param
            )
            param_decls.append(param_decl)

        return param_decls

    def make_structure_type_enum(self, typeinfo, typename):
        """Generate the VkStructureType enumeration value for the specified structure type."""
        members = typeinfo.elem.findall('.//member')

        for member in members:
            membername = noneStr(member.find('name').text)

            # We only care about structures with an sType, which can be included in a pNext chain.
            if membername == 'sType':
                # Check for value in the XML element.
                values = member.attrib.get('values')

                if values:
                    return values
        return None

    def is_counted_static_array(self, value):
        """Check for a static array whose registry 'len' names a sibling count member (e.g. memoryTypes[VK_MAX_MEMORY_TYPES] with len="memoryTypeCount")."""
        return bool(value.array_capacity) and (value.array_length_value is not None)

    def is_decoded_before(self, struct_name, first, second):
        """Check that struct member 'first' is declared, and so decoded, before member 'second'."""
        members = self.all_struct_members.get(struct_name)
        if not members:
            return False
        names = [member.name for member in members]
        return (first.name in names) and (second.name in names) and (names.index(first.name) < names.index(second.name))

    def make_array_length_expression(self, value, prefix=''):
        """Generate an expression for the length of a given array value."""
        length_expr = value.array_length
        length_value = value.array_length_value

        if length_value:
            if length_value.is_pointer:
                # Add implicit dereference when length expr == pointer name
                if length_value.name == length_expr:
                    length_expr = '*' + length_expr
                # Add null check to length value behind pointer
                length_expr = '({length_value.name} != nullptr) ? ({length_expr}) : 0'.format(
                    length_value=length_value, length_expr=length_expr
                )
            elif self.needs_length_cast_to_size_t(length_value.base_type):
                # Static cast 64-bit length expression to eliminate warning in 32-bit builds
                length_expr = 'static_cast<size_t>({})'.format(length_expr)
            # Add prefix to parameter in the length expression
            length_expr = length_expr.replace(
                length_value.name, prefix + length_value.name
            )
        return length_expr

    def make_counted_static_array_length_var(self, value):
        """Name of the local holding the clamped element count of a counted static array."""
        return '{}_count'.format(value.name)

    def make_counted_static_array_preamble(self, name, value, prefix=''):
        """Generate the declaration of the clamped element count for a counted static array, or None otherwise.

        The count is runtime data; the clamp keeps it from indexing past the fixed-extent array it describes.
        Callers emit this line ahead of the encoder call produced by make_encoder_method_call().
        """
        if not self.is_counted_static_array(value):
            return None
        return 'const size_t {} = ParameterEncoder::ClampStaticArrayLength({}, {}, "{}::{}");'.format(
            self.make_counted_static_array_length_var(value),
            self.make_array_length_expression(value, prefix),
            value.array_capacity, name, value.name
        )

    def make_array2d_length_expression(self, value, values, prefix=''):
        length_exprs = value.array_length.split(',')
        is_parent_struct = value.base_type in self.children_structs
        if is_parent_struct or len(length_exprs) == value.pointer_count:
            # All dimensions are provided in the xml
            # -- OR --
            # Parent types are of unknown size without knowing the underlying
            # as type as realized, and will be handled dynamically with overloads
            lengths = []
            for length_expr in length_exprs:
                # Prefix members
                for v in values:
                    length_expr = re.sub(
                        r'\b({})\b'.format(v.name), r'{}\1'.format(prefix),
                        length_expr
                    )
                lengths.append(length_expr)
            if is_parent_struct:
                # the final dimensional size is unknown, but present
                lengths.append('1')
            return lengths
        else:
            # XML does not provide lengths for all dimensions, instantiate a specialization of ArraySize2D to fetch the sizes
            type_list = ', '.join([self.clean_type_define(v.full_type) for v in values])
            arg_list = ', '.join([v.name for v in values])
            return ['ArraySize2D<{}>({})'.format(type_list, arg_list)]

    def make_encoder_method_call(
        self, name, value, values, prefix, omit_output_param=None
    ):
        """Generate a parameter encoder method call invocation."""
        arg_name = prefix + value.name
        if self.is_generic_struct_handle_value(
            name, value.name
        ) or self.is_generic_cmd_handle_value(name, value.name):
            handle_type_name = prefix
            if self.is_generic_struct_handle_value(name, value.name):
                handle_type_name += self.get_generic_struct_handle_type_value(
                    name, value.name
                )
            else:
                handle_type_name += self.get_generic_cmd_handle_type_value(
                    name, value.name
                )
            wrapper = self.get_wrapper_prefix_from_type(name)
            arg_name = '{}::GetWrappedId({}, {})'.format(
                wrapper, arg_name, handle_type_name
            )

        args = [arg_name]

        is_struct = False
        is_string = False
        is_funcp = False

        type_name = self.make_invocation_type_name(value.base_type)
        is_handle = self.is_handle(value.base_type)
        is_atom = self.is_atom(value.base_type)
        is_opaque = self.is_opaque(value.base_type)

        if self.is_struct(type_name):
            args = ['encoder'] + args
            is_struct = True
            method_call = 'EncodeStruct'
        else:
            method_call = 'encoder->Encode'
            if type_name in ['String', 'WString']:
                is_string = True
            elif type_name == 'FunctionPtr':
                is_funcp = True
            elif is_atom:
                type_name = self.get_atom_encode_text(type_name)
            elif is_opaque:
                type_name = self.get_opaque_encode_text(type_name)
            elif self.has_basetype(type_name):
                type_base_type = self.get_basetype(type_name)
                if type_base_type in self.encode_types:
                    type_name = self.encode_types[type_base_type]

            method_call += type_name

        if is_string:
            if value.is_array and value.is_dynamic and value.pointer_count > 1:
                method_call += 'Array'
                args.append(self.make_array_length_expression(value, prefix))
        elif value.is_array:
            if value.pointer_count > 1:
                method_call += 'Array{}D'.format(value.pointer_count)
                args.extend(
                    self.make_array2d_length_expression(value, values, prefix)
                )
            elif ',' in value.array_length:
                method_call += '{}DMatrix'.format(
                    value.array_length.count(',') + 1
                )
                args.append(self.make_array_length_expression(value, prefix))
            else:
                method_call += 'Array'
                if self.is_counted_static_array(value):
                    # Declared by make_counted_static_array_preamble(), which callers emit first.
                    args.append(self.make_counted_static_array_length_var(value))
                else:
                    args.append(self.make_array_length_expression(value, prefix))
        elif is_struct:
            if value.is_pointer:
                method_call += 'Ptr'
        elif not (is_string or is_funcp):
            # Ignore string and function names, which do not use the Ptr/Value suffix
            if value.is_pointer:
                method_call += 'Ptr' * value.pointer_count
            else:
                method_call += 'Value'

        if is_handle or is_atom or is_opaque:
            wrapper_prefix = self.get_wrapper_prefix_from_type(value.base_type)
            method_call += '<{}>'.format(wrapper_prefix + '::' + value.base_type[2:] + 'Wrapper')

        if self.is_output_parameter(value) and omit_output_param:
            args.append(omit_output_param)

        return '{}({})'.format(method_call, ', '.join(args))

    def get_param_list_handles(self, values):
        """Create list of parameters that have handle types or are structs that contain handles."""
        handles = []
        for value in values:
            if self.is_handle(value.base_type):
                handles.append(value)
            elif self.is_struct(
                value.base_type
            ) and (value.base_type in self.structs_with_handles):
                handles.append(value)
        return handles

    def write_lines(self, lines, sep='\n'):
        if lines and len(lines):
            write(sep.join(lines), file=self.outFile)

    def get_named_struct_member(self, struct_name, member_name):
        return self.get_named_member(self.all_struct_members.get(struct_name), member_name)

    def get_named_member(self, members, member_name):
        """ lookup utility for any object with a name field
            None is intentionally valid s.t. the results of an empty get act as an empty list
        """
        if members:
            for member in members:
                if member.name == member_name:
                    return member
        return None

    def add_extension_handles(self, struct_name):
        added = False
        ext_var_name = self.get_extended_struct_var_name()
        next_member = self.get_named_struct_member(struct_name, ext_var_name)
        if next_member:
            if not struct_name in self.structs_with_handles:
                self.structs_with_handles[struct_name] = []

            if not self.get_named_member(self.structs_with_handles[struct_name], ext_var_name):
                self.structs_with_handles[struct_name].insert(0, next_member)
                added = True
        return added

    def struct_has_handles(self, typename):
        return self.is_struct(typename) and (typename in self.structs_with_handles)

    # Structs that might have handles include any struct KNOWN to have handles,
    # any struct that has GENERIC handles, and any struct that could be extended since
    # we do not know if any of the extendable structs have handles
    def struct_might_have_handles(self, typename):
        return (self.is_struct(typename)
                and ((typename in self.structs_with_handles)
                    or (typename in self.GENERIC_HANDLE_STRUCTS)
                    or (typename in self.all_possible_extendable_structs)))

    def child_struct_has_handles(self, typename):
        for child in self.children_structs.get(typename, []):
            if child in self.structs_with_handles:
                return True
        return False

    def get_param_prefix(self):
        return ''

    def get_param_accessor(self):
        return '->'
