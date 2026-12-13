#include "compiler_abi.h"
#include "register_reuse.h"

extern SdsReuseEntry *reuse_entries;
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
int ccm_same_expression(int left, int right);
extern int compare_saw_volatile;
int tree_uses_register_mask(int tree, int register_id);
extern SdsTypeHeader *codegen_expression_root;

static int register_entry_matches(SdsExpression *tree, int register_id)
{
  for ( SdsReuseEntry *entry = reuse_entries; entry; entry = entry->next )
  {
    if ( entry->register_id == register_id )
    {
      return (register_masks[entry->register_id] & ccm_busy_register_mask) == 0
        && ccm_same_expression((int)tree, (int)entry->expression)
        && !compare_saw_volatile
        && !tree_uses_register_mask((int)codegen_expression_root, entry->register_id);
    }
  }
  return 0;
}

int reuse_register_matches(SdsExpression *tree, int wanted_register)
{
  if ( register_entry_matches(tree, wanted_register) )
    return 1;

  unsigned int old_register = tree->value_or_left;
  tree->value_or_left = wanted_register;
  int matches = register_entry_matches(tree, old_register);
  tree->value_or_left = old_register;
  return matches;
}
