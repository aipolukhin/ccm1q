/* 004764a7. Prepend a copy of each reference from an existing occurrence. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpressionCandidate *candidate, SdsSourceUseRecordCandidate *reference) __asm__("FUN_0047646a");
extern SdsSubexpressionReference *__cdecl copy_orefs(SdsSubexpressionCandidate *candidate, const SdsSubexpressionOccurrence *occurrence) __asm__("FUN_004764a7");

SdsSubexpressionReference *__cdecl copy_orefs(SdsSubexpressionCandidate *candidate, const SdsSubexpressionOccurrence *occurrence)
{
  for (const SdsSubexpressionReference *pair = occurrence->candidate->references; pair; pair = pair->next)
    push_oref_pair(candidate, pair->reference);
  return nullptr;
}
