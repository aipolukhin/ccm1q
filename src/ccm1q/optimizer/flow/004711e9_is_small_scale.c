/* 004711e9 is_small_scale (READ: -4, -2, -1, 1, 2 or 4) */
#include "ccm1q_raw.h"
int __cdecl is_small_scale(int step) __asm__("FUN_004711e9");

int __cdecl is_small_scale(int step)
{
  int result; // eax

  switch ( step )
  {
    case -4:
    case -2:
    case -1:
    case 1:
    case 2:
    case 4:
      result = 1;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
