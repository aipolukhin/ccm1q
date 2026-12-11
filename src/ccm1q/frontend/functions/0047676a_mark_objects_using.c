/* 0047676a. Invalidate subexpressions that reference the supplied source variable. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern int __cdecl mark_objects_using(const void *source_owner) __asm__("FUN_0047676a");

int __cdecl mark_objects_using(const void *source_owner)
{
  for (SdsSubexpressionCandidate *candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (candidate->invalidated)
      continue;
    for (const SdsSubexpressionReference *pair = candidate->references; pair; pair = pair->next)
    {
      const SdsSourceUseRecordCandidate *reference = pair->reference;
      if (!reference->polymorphic_0c && reference->owner_identity_10 == source_owner)
        candidate->invalidated = 1;
    }
  }
  return 0;
}
