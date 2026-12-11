/* 00485536 reuse_register_matches (READ: the reuse entry of the wanted register (or, with the node retargeted, of its own) holds the node's expression) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int __cdecl ccm_same_expression(int a1, int a2) __asm__("FUN_004848f7");
extern int compare_saw_volatile __asm__("DAT_004bb8ac");
extern _DWORD __cdecl tree_uses_register_mask(int, _DWORD) __asm__("FUN_00420a89");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
int __cdecl reuse_register_matches(int node, int wanted_register) __asm__("FUN_00485536");

int __cdecl reuse_register_matches(int node, int wanted_register)
{
  int entry; // [esp+Ch] [ebp-Ch]
  int entry_link; // [esp+10h] [ebp-8h]
  int old_link; // [esp+10h] [ebp-8h]
  int old_register; // [esp+14h] [ebp-4h]

  for ( entry_link = reuse_entries; entry_link; entry_link = *(_DWORD *)entry_link )
  {
    entry = entry_link;
    if ( *(__int16 *)(entry_link + 8) == wanted_register )
      break;
  }
  if ( entry_link
    && (register_masks[*(__int16 *)(entry + 8)] & ccm_busy_register_mask) == 0
    && ccm_same_expression(node, *(_DWORD *)(entry + 12))
    && !compare_saw_volatile
    && !tree_uses_register_mask(codegen_expression_root, *(__int16 *)(entry + 8)) )
  {
    return 1;
  }
  old_register = *(_DWORD *)(node + 28);
  *(_DWORD *)(node + 28) = wanted_register;
  for ( old_link = reuse_entries; old_link; old_link = *(_DWORD *)old_link )
  {
    entry = old_link;
    if ( *(__int16 *)(old_link + 8) == old_register )
      break;
  }
  if ( !old_link
    || (register_masks[*(__int16 *)(entry + 8)] & ccm_busy_register_mask) != 0
    || !ccm_same_expression(node, *(_DWORD *)(entry + 12))
    || compare_saw_volatile
    || tree_uses_register_mask(codegen_expression_root, *(__int16 *)(entry + 8)) )
  {
    *(_DWORD *)(node + 28) = old_register;
    return 0;
  }
  else
  {
    *(_DWORD *)(node + 28) = old_register;
    return 1;
  }
}
