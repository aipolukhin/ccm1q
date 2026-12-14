#ifndef CCM1Q_SUBEXPRESSION_ANALYSIS_H
#define CCM1Q_SUBEXPRESSION_ANALYSIS_H

typedef struct SdsSubexpression SdsSubexpression;
typedef struct SdsSubexpressionOccurrence SdsSubexpressionOccurrence;
typedef struct SdsSubexpressionReference SdsSubexpressionReference;

struct SdsSubexpression {
  SdsSubexpression *next;
  SdsSubexpression *previous;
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
  SdsSubexpression *candidate;
  SdsSourceStatement *item;
  SdsExpression *expression;
};

struct SdsSubexpressionReference {
  SdsSubexpressionReference *next;
  SdsSourceUseRecord *reference;
};

_Static_assert(__builtin_offsetof(SdsExpression, subexpression_occurrence) == 0x18,
               "subexpression occurrence word in the host node layout");

_Static_assert(sizeof(SdsSubexpression) == 36 &&
               __builtin_offsetof(SdsSubexpression, occurrence_count) == 8 &&
               __builtin_offsetof(SdsSubexpression, references) == 28 &&
               __builtin_offsetof(SdsSubexpression, promote) == 32 &&
               __builtin_offsetof(SdsSubexpression, invalidated) == 33 &&
               sizeof(SdsSubexpressionOccurrence) == 20 &&
               __builtin_offsetof(SdsSubexpressionOccurrence, expression) == 16 &&
               sizeof(SdsSubexpressionReference) == 8 &&
               __builtin_offsetof(SdsSubexpressionReference, reference) == 4,
               "SDS local subexpression record layouts");


static inline int ccm_subexpression_profitable(unsigned int count, unsigned int weight,
                                               int threshold, int low_cost, int high_cost)
{
  unsigned int factor = (int)count >= threshold ? high_cost : low_cost;
  unsigned int benefit = count * weight;
  unsigned int cost = count * factor + weight + 1u;
  return (int)benefit > (int)cost;
}

int single_use_reference(const SdsSourceStatement *statement);
void mark_objects_of_item(const SdsSourceStatement *statement);

#endif
