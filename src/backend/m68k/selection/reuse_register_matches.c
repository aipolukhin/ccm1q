#include "compiler_abi.h"
extern SdsReuseEntry *reuse_entries;
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
extern int __cdecl ccm_same_expression(int, int);
extern int compare_saw_volatile;
extern unsigned int __cdecl tree_uses_register_mask(int, unsigned int);
extern SdsTypeHeader *codegen_expression_root;
int __cdecl reuse_register_matches(int node, int wanted_register);

int __cdecl reuse_register_matches(int node, int wanted_register)
{
  int entry;
  int entry_link;
  int old_link;
  int old_register;

  for ( entry_link = reuse_entries; entry_link; entry_link = *(unsigned int *)entry_link )
  {
    entry = entry_link;
    if ( *(short *)(entry_link + 8) == wanted_register )
      break;
  }
  if ( entry_link
    && (register_masks[*(short *)(entry + 8)] & ccm_busy_register_mask) == 0
    && ccm_same_expression(node, *(unsigned int *)(entry + 12))
    && !compare_saw_volatile
    && !tree_uses_register_mask(codegen_expression_root, *(short *)(entry + 8)) )
  {
    return 1;
  }
  old_register = *(unsigned int *)(node + 28);
  *(unsigned int *)(node + 28) = wanted_register;
  for ( old_link = reuse_entries; old_link; old_link = *(unsigned int *)old_link )
  {
    entry = old_link;
    if ( *(short *)(old_link + 8) == old_register )
      break;
  }
  if ( !old_link
    || (register_masks[*(short *)(entry + 8)] & ccm_busy_register_mask) != 0
    || !ccm_same_expression(node, *(unsigned int *)(entry + 12))
    || compare_saw_volatile
    || tree_uses_register_mask(codegen_expression_root, *(short *)(entry + 8)) )
  {
    *(unsigned int *)(node + 28) = old_register;
    return 0;
  }
  else
  {
    *(unsigned int *)(node + 28) = old_register;
    return 1;
  }
}
