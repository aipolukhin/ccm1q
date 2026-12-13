/* Group equivalent subexpressions and append their occurrences. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern SdsSubexpression *subexpression_tail;
extern SdsSourceStatement *subexpression_item;
extern SdsSubexpression **allocate_subexpression(SdsSubexpression **slot);
extern SdsSubexpressionOccurrence **allocate_subexpression_occurrence(SdsSubexpressionOccurrence **slot);
extern SdsSubexpressionOccurrence *note_subexpression(SdsExpression *expression, int weight);
extern void add_orefs(SdsSubexpression *candidate, SdsExpression *expression);

extern int ccm_expression_identity(int expression);
extern int ccm_same_expression(int left, int right);

SdsSubexpressionOccurrence *note_subexpression(SdsExpression *expression, int weight)
{
  SdsSubexpression *candidate;
  int identity = ccm_expression_identity((int)expression);

  for (candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    if (!candidate->invalidated && candidate->identity == identity && candidate->weight == weight &&
        ccm_same_expression((int)expression, (int)candidate->first_occurrence->expression))
      break;
  }

  if (!candidate)
  {
    allocate_subexpression(&candidate);
    candidate->promote = 0;
    candidate->invalidated = 0;
    candidate->occurrence_count = 0;
    candidate->identity = identity;
    candidate->weight = weight;
    candidate->first_occurrence = 0;
    candidate->last_occurrence = 0;
    candidate->references = 0;

    /* Insert after existing candidates of the same weight. */
    SdsSubexpression *after = subexpression_head;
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
  allocate_subexpression_occurrence(&occurrence);
  occurrence->item = subexpression_item;
  occurrence->candidate = candidate;
  occurrence->expression = expression;
  occurrence->next = 0;
  occurrence->previous = candidate->last_occurrence;
  candidate->last_occurrence = occurrence;
  if (++candidate->occurrence_count == 1)
    candidate->first_occurrence = occurrence;
  else
    occurrence->previous->next = occurrence;
  expression->subexpression_occurrence = occurrence;
  return occurrence;
}
