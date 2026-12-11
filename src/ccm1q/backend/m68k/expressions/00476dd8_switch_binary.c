/* 00476dd8 switch_binary (READ: emit_switch's 'binary' emitter (the strategy table 004ae1e8's entry 3): the selector ranged (switch_range: its shift); with cases a compare tree over the case list from the first case's iterator to the last's (emit_binary_tree, bounds 0 and -1), else the default jump unless the block falls into it (falls_into). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy; its tree's iterators typed).) */
#include "ccm1q_raw.h"
extern int __cdecl switch_range(int, _DWORD *) __asm__("FUN_0047a669");
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int) __asm__("FUN_0047a241");
extern _DWORD __cdecl emit_binary_tree(unsigned int, _DWORD, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, int, _DWORD, int, int) __asm__("FUN_00476ee4");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char str_default[] __asm__("s_;_default_004ae2d8");
int __cdecl switch_binary(unsigned int switch_info, _DWORD *switch_node, _DWORD *range_info) __asm__("FUN_00476dd8");

int __cdecl switch_binary(unsigned int switch_info, _DWORD *switch_node, _DWORD *range_info)
{
  unsigned int *first_case; // eax
  unsigned int *last_case; // eax
  int result; // eax
  unsigned int last_buffer[4]; // [esp+Ch] [ebp-48h] BYREF
  unsigned int first_buffer[4]; // [esp+1Ch] [ebp-38h] BYREF
  unsigned int first_index; // [esp+3Ch] [ebp-18h]
  unsigned int first_chunk; // [esp+40h] [ebp-14h]
  unsigned int first_relative; // [esp+44h] [ebp-10h]
  unsigned int first_owner; // [esp+48h] [ebp-Ch]
  int default_label; // [esp+4Ch] [ebp-8h]
  int range_shift; // [esp+50h] [ebp-4h]

  range_shift = switch_range((int)switch_node, range_info);
  default_label = *(_DWORD *)(switch_node[10] + 12);
  if ( *(_DWORD *)(switch_info + 60) )
  {
    first_case = make_chunk_iterator(first_buffer, switch_info, 0);
    first_index = *first_case;
    first_chunk = first_case[1];
    first_relative = first_case[2];
    first_owner = first_case[3];
    last_case = make_chunk_iterator(last_buffer, switch_info, *(_DWORD *)(switch_info + 60) - 1);
    return emit_binary_tree(switch_info, switch_node[12], first_index, first_chunk, first_relative, first_owner, *last_case, last_case[1], last_case[2], last_case[3], default_label, 0, -1, range_shift);
  }
  else
  {
    result = falls_into(switch_node, switch_node[10]);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
