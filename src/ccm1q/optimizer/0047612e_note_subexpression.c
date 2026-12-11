/* 0047612e. Group equivalent subexpressions and append their occurrences. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern SdsSubexpressionCandidate *subexpression_tail __asm__("DAT_004b990c");
extern SdsSourceStatementCandidate *subexpression_item __asm__("DAT_004b9900");
extern SdsSubexpressionCandidate **__cdecl allocate_block36_58(SdsSubexpressionCandidate **slot) __asm__("FUN_00476b99");
extern SdsSubexpressionOccurrence **__cdecl allocate_block20_58(SdsSubexpressionOccurrence **slot) __asm__("FUN_00476bc1");
extern SdsSubexpressionOccurrence *__cdecl note_subexpression(SdsNodeCandidate *expression, int weight) __asm__("FUN_0047612e");
extern void __cdecl add_orefs(SdsSubexpressionCandidate *candidate, SdsNodeCandidate *expression) __asm__("FUN_00476376");

extern int __cdecl ccm_expression_identity(int expression) __asm__("FUN_0043cf60");
extern int __cdecl ccm_same_expression(int left, int right) __asm__("FUN_004848f7");

SdsSubexpressionOccurrence *__cdecl note_subexpression(SdsNodeCandidate *expression, int weight)
{
  SdsSubexpressionCandidate *candidate;
  int identity = ccm_expression_identity((int)expression);

  for (candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (!candidate->invalidated && candidate->identity == identity && candidate->weight == weight &&
        ccm_same_expression((int)expression, (int)candidate->first_occurrence->expression))
      break;
  }

  if (!candidate)
  {
    allocate_block36_58(&candidate);
    candidate->promote = 0;
    candidate->invalidated = 0;
    candidate->occurrence_count = 0;
    candidate->identity = identity;
    candidate->weight = weight;
    candidate->first_occurrence = nullptr;
    candidate->last_occurrence = nullptr;
    candidate->references = nullptr;

    /* Insert after existing candidates of the same weight. */
    SdsSubexpressionCandidate *after = subexpression_head;
    while (after && after->weight >= weight)
      after = after->next;
    candidate->next = after;
    if (after)
    {
      candidate->previous = after->previous;
      after->previous = candidate;
    }
    else
    {
      candidate->previous = subexpression_tail;
      subexpression_tail = candidate;
    }
    if (candidate->previous)
      candidate->previous->next = candidate;
    else
      subexpression_head = candidate;
    add_orefs(candidate, expression);
  }

  SdsSubexpressionOccurrence *occurrence;
  allocate_block20_58(&occurrence);
  occurrence->item = subexpression_item;
  occurrence->candidate = candidate;
  occurrence->expression = expression;
  occurrence->next = nullptr;
  occurrence->previous = candidate->last_occurrence;
  candidate->last_occurrence = occurrence;
  if (++candidate->occurrence_count == 1)
    candidate->first_occurrence = occurrence;
  else
    occurrence->previous->next = occurrence;
  set_node_subexpression_occurrence(expression, occurrence);
  return occurrence;
}
