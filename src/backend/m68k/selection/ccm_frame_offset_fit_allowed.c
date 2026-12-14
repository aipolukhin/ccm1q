#include "compiler_abi.h"
#include "function_codegen.h"
#include "instruction_rules.h"


int ccm_frame_offset_fit_allowed(int constraint)
{
  switch (constraint)
  {
    case M68K_CONST_WORD_WITH_SIGN:
    case M68K_CONST_SIGNED_WORD:
    case M68K_CONST_LONG:
    case M68K_CONST_SIGNED_WORD_WITH_NEXT_LONG:
    case M68K_CONST_SIGNED_WORD_WITH_THIRD_LONG:
      return 1;
    case M68K_CONST_BYTE_WITH_SIGN:
    case M68K_CONST_SIGNED_BYTE:
      return frame_pointer_mode == SDS_FRAME_STACK_BYTE_DISPLACEMENT;
    default:
      return 0;
  }
}
