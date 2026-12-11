/* 004766cf. Invalidate subexpressions that depend on the supplied alias class. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern int __cdecl mark_objects_aliasing(int alias_class) __asm__("FUN_004766cf");

extern int __cdecl chkalias(int first, int second) __asm__("FUN_00483ea9");

int __cdecl mark_objects_aliasing(int alias_class)
{
  for (SdsSubexpressionCandidate *candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (candidate->invalidated)
      continue;
    for (const SdsSubexpressionReference *pair = candidate->references; pair; pair = pair->next)
    {
      int reference_alias_class = pair->reference->polymorphic_0c;
      if (reference_alias_class && chkalias(alias_class, reference_alias_class))
        candidate->invalidated = 1;
    }
  }
  return 0;
}
