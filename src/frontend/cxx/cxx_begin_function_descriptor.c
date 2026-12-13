#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int);
extern int stack_top_mode(void);
SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode);

SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode)
{
  int descriptor_address;
  ccm_create_internal_symbol(&descriptor_address, 0, SDS_SYMBOL_FORMAL_LIST, 0);
  int mode = use_scope_mode ? stack_top_mode() : compiler_options.encode_formal_argument_sizes ? 2 : 0;
  SdsFunctionDescriptor *descriptor = (SdsFunctionDescriptor *)descriptor_address;
  descriptor->flags_and_parameter_count = mode | 1;
  return descriptor;
}
