#include "compiler_abi.h"
#include "frontend_scope.h"

int push_stack_mode(const unsigned char *name)
{
  int mode = function_mode_code(name);
  if (mode == SDS_FUNCTION_MODE_INVALID)
    return 0;

  SdsFunctionModeFrame *frame;
  allocate_mode_stack_cell(&frame);
  frame->previous = mode_stack_top;
  frame->mode = mode;
  mode_stack_top = frame;
  return 1;
}
