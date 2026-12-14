#include "compiler_abi.h"
#include "frontend_scope.h"
#include "options_file.h"

int init_mode_stack(void)
{
  allocate_mode_stack_cell(&mode_stack_top);
  SdsFunctionModeFrame *frame = mode_stack_top;
  frame->previous = 0;
  frame->mode = compiler_options.encode_formal_argument_sizes ? SDS_FUNCTION_MODE_ARGUMENT_BYTES : SDS_FUNCTION_MODE_DEFAULT;
  return (int)frame;
}
