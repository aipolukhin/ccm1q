#include "ccm1q_raw.h"
#include "inverse.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern SdsSubexpressionCandidate *subexpression_tail __asm__("DAT_004b990c");
extern int subexpression_low_cost __asm__("DAT_004ae168");
extern int subexpression_high_cost __asm__("DAT_004ae16c");
extern int subexpression_cost_threshold __asm__("DAT_004ae170");
extern int __cdecl promote_costly_objects(void) __asm__("FUN_00476802");

/* 00476882–00476897. Four WineDbg comparisons and the naturally promoted
   weight-11 candidate with two occurrences. The latter exercises discounting. */
static const struct {
  unsigned int count;
  unsigned int weight;
  unsigned int factor;
  unsigned int promoted;
} cases[] = {
  {2u, 0x40000000u, 0x60000002u, 0u},
  {1u, 0x00000005u, 0x7ffffffau, 1u},
  {1u, 0x7fffffffu, 0x80000005u, 1u},
  {1u, 0x00000005u, 0xffffffffu, 0u},
  {2u, 11u, 2u, 1u},
};

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");

/* O(1) time and space per case, each with one candidate and one leaf. */
int test_main(int argc, const char **argv, const char **envp)
{
  (void)argc;
  (void)argv;
  (void)envp;
  for (unsigned int index = 0; index < sizeof(cases) / sizeof(*cases); ++index)
  {
    unsigned int count = cases[index].count;
    unsigned int weight = cases[index].weight;
    unsigned int factor = cases[index].factor;
    unsigned int expected = cases[index].promoted;
    SdsSubexpressionCandidate candidate = {.occurrence_count = count, .weight = (int)weight};
    SdsNodeCandidate expression = {.opcode = 8};
    SdsSubexpressionOccurrence occurrence = {.candidate = &candidate, .expression = &expression};
    expression.unknown_18 = (unsigned int)&occurrence;
    candidate.first_occurrence = &occurrence;
    candidate.last_occurrence = &occurrence;
    subexpression_head = &candidate;
    subexpression_tail = &candidate;
    subexpression_cost_threshold = 2;
    subexpression_high_cost = count >= 2 ? (int)factor : 0;
    subexpression_low_cost = count < 2 ? (int)factor : 0;

    if (ccm_subexpression_profitable(count, weight, subexpression_cost_threshold, subexpression_low_cost, subexpression_high_cost) != expected)
      return 10 + index;
    int returned = promote_costly_objects();
    unsigned int final_count = expected ? 1u : count;
    if (candidate.promote != expected || candidate.occurrence_count != final_count || returned)
      return 20 + index;
    int original_count = count;
    unsigned char original_flag = 0;
    InvDriverCall call = {.kind = INV_DRIVER_SUBTRACT, .a = (unsigned int)&expression, .b = count - 1u};
    if (inv_promote_costly_objects_member(&original_count, &original_flag, 1, returned, &call, expected) != 1)
      return 30 + index;
    if (inv_promote_costly_objects_member(&original_count, &original_flag, 1, returned, &call, 1u - expected) != 0)
      return 40 + index;
  }
  subexpression_head = nullptr;
  subexpression_tail = nullptr;
  return 0;
}
