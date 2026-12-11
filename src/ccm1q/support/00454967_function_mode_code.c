/* 00454967 function_mode_code (READ: a #pragma function argument's mode, compared without case (compare_folded): "called" 2, "calling" 0, another -1. Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl compare_folded(char *, int) __asm__("FUN_00492602");
extern char str_called[] __asm__("s_called_004a7b80");
extern char str_calling[] __asm__("s_calling_004a7b88");
int __cdecl function_mode_code(int name) __asm__("FUN_00454967");

int __cdecl function_mode_code(int name)
{
  if ( !compare_folded(str_called, name) )
    return 2;
  if ( compare_folded(str_calling, name) )
    return -1;
  return 0;
}
