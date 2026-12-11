/* 0040ab60 enter_block_scope (READ: with the flag push_numbered_scope; a new 28-byte scope (allocate_block28_30) under the current block scope DAT_004be878 (its +0, the last of its children +4 by +8), its +0x18 halfword the scope stack top's first, the current scope it) */
#include "ccm1q_raw.h"
extern int push_numbered_scope(void) __asm__("FUN_0047b2a5");
extern _DWORD __cdecl allocate_block28_30(_DWORD **) __asm__("FUN_00429b07");
extern int current_block_scope __asm__("DAT_004be878");
extern int scope_stack_top __asm__("DAT_004bcc24");
_DWORD *__cdecl enter_block_scope(int number_it) __asm__("FUN_0040ab60");

_DWORD *__cdecl enter_block_scope(int number_it)
{
  _DWORD *scope_view; // [esp+Ch] [ebp-Ch]
  _DWORD *scope; // [esp+10h] [ebp-8h] BYREF
  int sibling; // [esp+14h] [ebp-4h]

  if ( number_it )
    push_numbered_scope();
  allocate_block28_30(&scope);
  scope_view = scope;
  *scope = current_block_scope;
  *((_WORD *)scope_view + 12) = *(_WORD *)scope_stack_top;
  if ( *(_DWORD *)(current_block_scope + 4) )
  {
    for ( sibling = *(_DWORD *)(current_block_scope + 4); *(_DWORD *)(sibling + 8); sibling = *(_DWORD *)(sibling + 8) )
      ;
    *(_DWORD *)(sibling + 8) = scope;
  }
  else
  {
    *(_DWORD *)(current_block_scope + 4) = scope;
  }
  current_block_scope = (int)scope;
  return scope;
}
