/* 00470ccd ccm_frame_offset_fit_allowed (READ: frame-offset constants; {14,15} only with frame_pointer_mode 1) */
#include "ccm1q_raw.h"
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
BOOL __cdecl ccm_frame_offset_fit_allowed(int operand_mode) __asm__("FUN_00470ccd");

BOOL __cdecl ccm_frame_offset_fit_allowed(int operand_mode)
{
  if ( operand_mode == 16 || operand_mode == 18 || operand_mode == 17 || operand_mode == 21 || operand_mode == 22 )
    return 1;
  return frame_pointer_mode == 1 && (operand_mode == 14 || operand_mode == 15);
}
