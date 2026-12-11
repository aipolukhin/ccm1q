/* 004548ae init_mode_stack (READ: the mode stack top DAT_004b8684 (stack_top_mode) a new 8-byte cell: no next, mode 2 under opt_3b else 0) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl alloc_pool_2b34_8(_DWORD *a1) __asm__("FUN_00429b61");
extern int mode_stack_top __asm__("DAT_004b8684");
extern char opt_3b __asm__("DAT_004be67b");
int init_mode_stack() __asm__("FUN_004548ae");

int init_mode_stack()
{
  int frame_address; // [esp+Ch] [ebp-4h]

  alloc_pool_2b34_8(&mode_stack_top);
  frame_address = mode_stack_top;
  *(_DWORD *)mode_stack_top = 0;
  if ( opt_3b )
    *(_DWORD *)(frame_address + 4) = 2;
  else
    *(_DWORD *)(frame_address + 4) = 0;
  return frame_address;
}
