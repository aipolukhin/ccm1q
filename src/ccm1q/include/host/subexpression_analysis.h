#ifndef CCM1Q_SUBEXPRESSION_ANALYSIS_H
#define CCM1Q_SUBEXPRESSION_ANALYSIS_H

typedef struct SdsSubexpressionCandidate SdsSubexpressionCandidate;
typedef struct SdsSubexpressionOccurrence SdsSubexpressionOccurrence;
typedef struct SdsSubexpressionReference SdsSubexpressionReference;

struct SdsSubexpressionCandidate {
  SdsSubexpressionCandidate *next;
  SdsSubexpressionCandidate *previous;
  unsigned int occurrence_count;
  int weight;
  int identity;
  SdsSubexpressionOccurrence *first_occurrence;
  SdsSubexpressionOccurrence *last_occurrence;
  SdsSubexpressionReference *references;
  unsigned char promote;
  unsigned char invalidated;
};

struct SdsSubexpressionOccurrence {
  SdsSubexpressionOccurrence *next;
  SdsSubexpressionOccurrence *previous;
  SdsSubexpressionCandidate *candidate;
  SdsSourceStatementCandidate *item;
  SdsNodeCandidate *expression;
};

struct SdsSubexpressionReference {
  SdsSubexpressionReference *next;
  SdsSourceUseRecordCandidate *reference;
};

/* 0047612e stores this back-reference and 00476376 and 004768d3 read it.
   The parser's scratch nodes use the same word for other data. */
_Static_assert(__builtin_offsetof(SdsNodeCandidate, unknown_18) == 0x18,
               "subexpression occurrence word in the host node layout");

/* O(1) time and space. The caller supplies an expression in the optimizer. */
static inline SdsSubexpressionOccurrence *node_subexpression_occurrence(const SdsNodeCandidate *node)
{
  return (SdsSubexpressionOccurrence *)node->unknown_18;
}

/* O(1) time and space. Store the back-reference in its original ILP32 slot. */
static inline void set_node_subexpression_occurrence(SdsNodeCandidate *node, SdsSubexpressionOccurrence *occurrence)
{
  node->unknown_18 = (unsigned int)occurrence;
}

_Static_assert(sizeof(SdsSubexpressionCandidate) == 36 &&
               __builtin_offsetof(SdsSubexpressionCandidate, occurrence_count) == 8 &&
               __builtin_offsetof(SdsSubexpressionCandidate, references) == 28 &&
               __builtin_offsetof(SdsSubexpressionCandidate, promote) == 32 &&
               __builtin_offsetof(SdsSubexpressionCandidate, invalidated) == 33 &&
               sizeof(SdsSubexpressionOccurrence) == 20 &&
               __builtin_offsetof(SdsSubexpressionOccurrence, expression) == 16 &&
               sizeof(SdsSubexpressionReference) == 8 &&
               __builtin_offsetof(SdsSubexpressionReference, reference) == 4,
               "SDS local subexpression record layouts");

/* O(1) time and space. 00476839 selects the factor by signed count.
   At 00476885 the wrapped 32-bit cost and benefit are compared as signed words. */
static inline int ccm_subexpression_profitable(unsigned int count, unsigned int weight,
                                               int threshold, int low_cost, int high_cost)
{
  unsigned int factor = (int)count >= threshold ? high_cost : low_cost;
  unsigned int benefit = count * weight;
  unsigned int cost = count * factor + weight + 1u;
  return (int)benefit > (int)cost;
}

#endif
