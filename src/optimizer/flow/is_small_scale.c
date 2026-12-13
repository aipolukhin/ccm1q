#include "compiler_abi.h"
int __cdecl is_small_scale(int step);

int __cdecl is_small_scale(int step)
{
  int result;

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
