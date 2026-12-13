/* Invalidate subexpressions through an item's counted references. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"
#include "ir_action_codes.h"

extern int __cdecl mark_objects_aliasing(int alias_class);
extern int __cdecl mark_objects_using(const void *source_owner);

int *__cdecl mark_objects_of_item(const SdsSourceStatement *item);

int *__cdecl mark_objects_of_item(const SdsSourceStatement *item)
{
  if (!item->next && ((const SdsBasicBlock *)item->owner_block)->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION)
    return item->owner_block;

  for (const SdsSourceUseRecord *reference = item->first_use; reference; reference = reference->next)
  {
    if (reference->alias_class)
    {
      /* This pass tests both class counters for a nonzero byte. */
      if (reference->alias_definition_count || reference->implicit_alias_definition_count)
        mark_objects_aliasing(reference->alias_class);
    }
    else if (reference->definition_count)
    {
      mark_objects_using(reference->owner_identity);
    }
  }
  return 0;
}
