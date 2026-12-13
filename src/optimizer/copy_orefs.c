/* Prepend a copy of each reference from an existing occurrence. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

SdsSubexpressionReference *push_oref_pair(SdsSubexpression *candidate, SdsSourceUseRecord *reference);
SdsSubexpressionReference *copy_orefs(SdsSubexpression *candidate, const SdsSubexpressionOccurrence *occurrence)
{
  for (const SdsSubexpressionReference *pair = occurrence->candidate->references; pair; pair = pair->next)
    push_oref_pair(candidate, pair->reference);
  return 0;
}
