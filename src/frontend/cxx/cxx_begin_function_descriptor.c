#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "frontend_scope.h"
#include "options_file.h"
#include "symbol_kinds.h"

SdsFunctionDescriptor *cxx_begin_function_descriptor(int use_scope_mode)
{
  SdsFunctionDescriptor *descriptor =
      (SdsFunctionDescriptor *)ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_LIST, 0);
  int mode = SDS_FUNCTION_MODE_DEFAULT;
  if (use_scope_mode)
    mode = stack_top_mode();
  else if (compiler_options.encode_formal_argument_sizes)
    mode = SDS_FUNCTION_MODE_ARGUMENT_BYTES;
  descriptor->flags_and_parameter_count = mode | 1;
  return descriptor;
}
