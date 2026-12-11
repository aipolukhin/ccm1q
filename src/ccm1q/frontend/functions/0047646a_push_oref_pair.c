/* 0047646a. Prepend an object reference to a candidate. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionReference **__cdecl allocate_block8_58(SdsSubexpressionReference **slot) __asm__("FUN_00476be9");
extern SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpressionCandidate *candidate, SdsSourceUseRecordCandidate *reference) __asm__("FUN_0047646a");

SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpressionCandidate *candidate, SdsSourceUseRecordCandidate *reference)
{
  SdsSubexpressionReference *pair;
  allocate_block8_58(&pair);
  pair->reference = reference;
  pair->next = candidate->references;
  candidate->references = pair;
  return pair;
}
