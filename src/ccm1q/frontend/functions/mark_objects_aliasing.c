/* Invalidate subexpressions that depend on the supplied alias class. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern int __cdecl mark_objects_aliasing(int alias_class);

extern int __cdecl chkalias(int first, int second);

int __cdecl mark_objects_aliasing(int alias_class)
{
  for (SdsSubexpression *candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (candidate->invalidated)
      continue;
    for (const SdsSubexpressionReference *pair = candidate->references; pair; pair = pair->next)
    {
      int reference_alias_class = pair->reference->alias_class;
      if (reference_alias_class && chkalias(alias_class, reference_alias_class))
        candidate->invalidated = 1;
    }
  }
  return 0;
}
