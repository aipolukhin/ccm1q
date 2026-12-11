/* 004518f0 add_location_life (READ: add_sclife, then (unless the variable is flagged 8) the lifetime label (5, class 81) and its home note at the life's event (add_lifetime_label)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl add_sclife(int, int, int, int, _DWORD) __asm__("FUN_0045195d");
extern _DWORD __cdecl add_lifetime_label(int, _DWORD, int, int, int) __asm__("FUN_0040845b");
int __cdecl add_location_life(int variable, int home_class, int home_value, int event) __asm__("FUN_004518f0");

int __cdecl add_location_life(int variable, int home_class, int home_value, int event)
{
  int result; // eax

  result = add_sclife(variable, home_class, home_value, event, 0);
  if ( result )
  {
    if ( (*(_BYTE *)(variable + 8) & 8) != 0 )
      *(_DWORD *)(result + 8) |= 8u;
    else
      return add_lifetime_label(result, *(_DWORD *)(result + 44), home_class, home_value, variable);
  }
  return result;
}
