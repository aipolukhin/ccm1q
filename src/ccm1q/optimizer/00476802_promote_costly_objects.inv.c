/* Inverse of promote_costly_objects (00476802). Replay each candidate's
   profitability check and the effect of its recorded count reductions.
   The native jle at 00476885 compares the wrapped cost words as signed. */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern int subexpression_low_cost __asm__("DAT_004ae168");
extern int subexpression_high_cost __asm__("DAT_004ae16c");
extern int subexpression_cost_threshold __asm__("DAT_004ae170");
extern int __cdecl promote_costly_objects(void) __asm__("FUN_00476802");

#define OBJECTS 65536
typedef struct {
  const unsigned int *address;
  unsigned int count;
} PromotionCount;
static PromotionCount model[OBJECTS];
static InvCountBefore reached[4096];

static int by_address(const void *left, const void *right)
{
  unsigned int a = (unsigned int)((const PromotionCount *)left)->address;
  unsigned int b = (unsigned int)((const PromotionCount *)right)->address;
  return a < b ? -1 : a > b;
}

static void no_free(void *node)
{
  (void)node;
}

/* O((n + v) log(n + v)) time, O(n + v) space for n candidates and v total
   nodes in the discounted trees, using the existing count inverse for each. */
int inv_promote_costly_objects_member(const int *counts_before, const unsigned char *flags_before, int object_count, int value, const InvDriverCall *calls, int count)
{
  const SdsSubexpressionCandidate *candidate;
  void *root = nullptr;
  int index, at = 0, result = 1;

  if (value || object_count > OBJECTS)
    return value ? 0 : -1;
  for (candidate = subexpression_head, index = 0; candidate; candidate = candidate->next, ++index)
  {
    if (index == object_count)
    {
      tdestroy(root, no_free);
      return 0;
    }
    model[index].address = &candidate->occurrence_count;
    model[index].count = (unsigned int)counts_before[index];
    if (!tsearch(&model[index], &root, by_address))
    {
      tdestroy(root, no_free);
      return -1;
    }
  }
  if (index != object_count)
  {
    tdestroy(root, no_free);
    return 0;
  }
  int use_signed_cost = !inv_rules_off("promote_signed_cost");
  for (candidate = subexpression_head, index = 0; candidate && result == 1; candidate = candidate->next, ++index)
  {
    unsigned int occurrence_count = model[index].count;
    if (use_signed_cost && ccm_subexpression_profitable(occurrence_count, candidate->weight,
                                                        subexpression_cost_threshold, subexpression_low_cost, subexpression_high_cost))
    {
      const SdsNodeCandidate *tree = candidate->first_occurrence->expression;
      unsigned int decrement = occurrence_count - 1u;
      if (candidate->promote != 1 || at >= count || calls[at].kind != INV_DRIVER_SUBTRACT ||
          calls[at].a != (unsigned int)tree || calls[at].b != decrement)
      {
        result = 0;
        break;
      }
      int reached_count = inv_subtract_tree_counts((const InvNode *)tree, (int)decrement, reached, 4096);
      if (reached_count < 0)
      {
        result = -1;
        break;
      }
      for (int visit = 0; visit < reached_count; ++visit)
      {
        PromotionCount key = {.address = reached[visit].address};
        PromotionCount **found = tfind(&key, &root, by_address);
        if (found)
          (*found)->count -= decrement * (unsigned int)reached[visit].visits;
      }
      ++at;
    }
    else if (candidate->promote != flags_before[index])
    {
      result = 0;
    }
  }
  if (result == 1)
  {
    for (candidate = subexpression_head, index = 0; candidate; candidate = candidate->next, ++index)
    {
      if (candidate->occurrence_count != model[index].count)
      {
        result = 0;
        break;
      }
    }
  }
  tdestroy(root, no_free);
  return result == 1 ? at == count : result;
}
