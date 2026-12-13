#include "compiler_abi.h"
extern char frame_pointer_mode;
int __cdecl ccm_frame_offset_fit_allowed(int operand_mode);

int __cdecl ccm_frame_offset_fit_allowed(int operand_mode)
{
  if ( operand_mode == 16 || operand_mode == 18 || operand_mode == 17 || operand_mode == 21 || operand_mode == 22 )
    return 1;
  return frame_pointer_mode == 1 && (operand_mode == 14 || operand_mode == 15);
}
