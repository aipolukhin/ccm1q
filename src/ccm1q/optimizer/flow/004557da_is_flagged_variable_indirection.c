/* 004557da is_flagged_variable_indirection (READ: an indirection of a VARIABLE whose symbol has 0x40 at +0x0a) */
#include "ccm1q_raw.h"
int __cdecl is_flagged_variable_indirection(int node_address) __asm__("FUN_004557da");

int __cdecl is_flagged_variable_indirection(int node_address)
{
  int address_expression; // [esp+10h] [ebp-4h]

  if ( !node_address )
    return 0;
  if ( *(_BYTE *)(node_address + 10) == 19 )
  {
    address_expression = *(_DWORD *)(node_address + 28);
    if ( *(_BYTE *)(address_expression + 10) == 9 && (*(_BYTE *)(*(_DWORD *)(address_expression + 28) + 10) & 0x40) != 0 )
      return 1;
  }
  return 0;
}
