/* Invalidate subexpressions that reference the supplied source variable. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern int __cdecl mark_objects_using(const void *source_owner);

int __cdecl mark_objects_using(const void *source_owner)
{
  for (SdsSubexpression *candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (candidate->invalidated)
      continue;
    for (const SdsSubexpressionReference *pair = candidate->references; pair; pair = pair->next)
    {
      const SdsSourceUseRecord *reference = pair->reference;
      if (!reference->alias_class && reference->owner_identity == source_owner)
        candidate->invalidated = 1;
    }
  }
  return 0;
}
