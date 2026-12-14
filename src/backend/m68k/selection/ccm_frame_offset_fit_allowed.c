#include "compiler_abi.h"
#include "instruction_rules.h"

extern char frame_pointer_mode;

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
      return frame_pointer_mode == 1;
    default:
      return 0;
  }
}
