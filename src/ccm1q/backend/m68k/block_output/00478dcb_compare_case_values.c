/* 00478dcb compare_case_values (READ: qsort comparator of case words (unsigned)) */
#include "ccm1q_raw.h"
int __cdecl compare_case_values(_DWORD *case_first, _DWORD *case_second) __asm__("FUN_00478dcb");

int __cdecl compare_case_values(_DWORD *case_first, _DWORD *case_second)
{
  if ( *case_second >= *case_first )
    return *case_second != *case_first;
  else
    return -1;
}
