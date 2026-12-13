/* Prepend an object reference to a candidate. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionReference **__cdecl allocate_subexpression_reference(SdsSubexpressionReference **slot);
extern SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpression *candidate, SdsSourceUseRecord *reference);

SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpression *candidate, SdsSourceUseRecord *reference)
{
  SdsSubexpressionReference *pair;
  allocate_subexpression_reference(&pair);
  pair->reference = reference;
  pair->next = candidate->references;
  candidate->references = pair;
  return pair;
}
