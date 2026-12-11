/* 00406dae find_flagged_symbol (READ: the symbol of a variable, or of an add of a constant and a variable, through indirections: 1 when its flags meet the mask, 2 through an indirection, 0 none) */
#include "ccm1q_raw.h"
int __cdecl find_flagged_symbol(int node, int symbol_out, int flags_mask) __asm__("FUN_00406dae");

int __cdecl find_flagged_symbol(int node, int symbol_out, int flags_mask)
{
  int inner_symbol; // [esp+Ch] [ebp-8h] BYREF
  int node_view; // [esp+10h] [ebp-4h]

  node_view = node;
  if ( *(_BYTE *)(node + 10) == 19 )
  {
    if ( find_flagged_symbol(*(_DWORD *)(node_view + 28), &inner_symbol, flags_mask) == 1 )
    {
      *(_DWORD *)symbol_out = inner_symbol;
      return 2;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    if ( *(_BYTE *)(node_view + 10) == 9 )
    {
      *(_DWORD *)symbol_out = *(_DWORD *)(node_view + 28);
    }
    else if ( *(_BYTE *)(node_view + 10) == 72
           && *(_BYTE *)(*(_DWORD *)(node_view + 28) + 10) == 8
           && *(_BYTE *)(*(_DWORD *)(node_view + 32) + 10) == 9 )
    {
      *(_DWORD *)symbol_out = *(_DWORD *)(*(_DWORD *)(node + 32) + 28);
    }
    else
    {
      node_view = node;
      if ( *(_BYTE *)(node + 10) != 72
        || *(_BYTE *)(*(_DWORD *)(node_view + 32) + 10) != 8
        || *(_BYTE *)(*(_DWORD *)(node_view + 28) + 10) != 9 )
      {
        return 0;
      }
      *(_DWORD *)symbol_out = *(_DWORD *)(*(_DWORD *)(node + 28) + 28);
    }
    return (*(_DWORD *)(*(_DWORD *)symbol_out + 8) & flags_mask) != 0;
  }
}
