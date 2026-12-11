/* 00454902 push_stack_mode (READ: the mode of a name (function_mode_code: called 2, calling 0, else -1 and 0 returned) pushed on the mode stack (an 8-byte cell from alloc_pool_2b34_8: the old top, the mode) as its top (mode_stack_top); 1. Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl function_mode_code(int) __asm__("FUN_00454967");
extern int *__cdecl alloc_pool_2b34_8(int *) __asm__("FUN_00429b61");
extern int mode_stack_top __asm__("DAT_004b8684");
int __cdecl push_stack_mode(int name) __asm__("FUN_00454902");

int __cdecl push_stack_mode(int name)
{
  _DWORD *cell; // [esp+Ch] [ebp-Ch] BYREF
  _DWORD *pushed; // [esp+10h] [ebp-8h]
  int mode; // [esp+14h] [ebp-4h]

  mode = function_mode_code(name);
  if ( mode == -1 )
    return 0;
  alloc_pool_2b34_8((int *)&cell);
  pushed = cell;
  *cell = mode_stack_top;
  pushed[1] = mode;
  mode_stack_top = (int)cell;
  return 1;
}
