/* 0043d689 is_variable_address (READ: VAR, ADD(CONST, VAR) or ADD(VAR, CONST); marks the entry +8 |= 0x800000) */
#include "ccm1q_raw.h"
int __cdecl is_variable_address(int node, _DWORD *entry_out) __asm__("FUN_0043d689");

int __cdecl is_variable_address(int node, _DWORD *entry_out)
{
  int variable; // [esp+1Ch] [ebp-8h]

  variable = node;
  if ( *(_BYTE *)(node + 10) == 9
    || *(_BYTE *)(node + 10) == 72
    && *(_BYTE *)(*(_DWORD *)(node + 28) + 10) == 8
    && (variable = *(_DWORD *)(node + 32), *(_BYTE *)(variable + 10) == 9)
    || *(_BYTE *)(node + 10) == 72
    && *(_BYTE *)(*(_DWORD *)(node + 32) + 10) == 8
    && (variable = *(_DWORD *)(node + 28), *(_BYTE *)(variable + 10) == 9) )
  {
    if ( entry_out )
      *entry_out = *(_DWORD *)(variable + 28);
    *(_DWORD *)(*(_DWORD *)(variable + 28) + 8) |= 0x800000u;
    return 1;
  }
  else
  {
    if ( entry_out )
      *entry_out = 0;
    return 0;
  }
}
