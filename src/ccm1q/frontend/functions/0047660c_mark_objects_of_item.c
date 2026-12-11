/* 0047660c. Invalidate subexpressions through an item's counted references. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern int __cdecl mark_objects_aliasing(int alias_class) __asm__("FUN_004766cf");
extern int __cdecl mark_objects_using(const void *source_owner) __asm__("FUN_0047676a");

int *__cdecl mark_objects_of_item(const SdsSourceStatementCandidate *item) __asm__("FUN_0047660c");

int *__cdecl mark_objects_of_item(const SdsSourceStatementCandidate *item)
{
  if (!item->next_04 && ((const SdsCompilerBlockCandidate *)item->block_candidate_0c)->branch_kind_24 == 7)
    return item->block_candidate_0c;

  for (const SdsSourceUseRecordCandidate *reference = item->use_head_1c; reference; reference = reference->next)
  {
    if (reference->polymorphic_0c)
    {
      /* This pass tests both class counters for a nonzero byte. */
      if (reference->class_definition_count_26 || reference->class_use_counter_27)
        mark_objects_aliasing(reference->polymorphic_0c);
    }
    else if (reference->routing_flag_21)
    {
      mark_objects_using(reference->owner_identity_10);
    }
  }
  return nullptr;
}
