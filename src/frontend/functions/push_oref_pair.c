/* Prepend an object reference to a candidate. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

SdsSubexpressionReference **allocate_subexpression_reference(SdsSubexpressionReference **slot);
SdsSubexpressionReference *push_oref_pair(SdsSubexpression *candidate, SdsSourceUseRecord *reference)
{
  SdsSubexpressionReference *pair;
  allocate_subexpression_reference(&pair);
  pair->reference = reference;
  pair->next = candidate->references;
  candidate->references = pair;
  return pair;
}
