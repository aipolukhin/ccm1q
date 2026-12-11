/* 004046e1 cost_threshold (READ: weighted_cost(NULL, cost_threshold_table[2*kind + marker])) */
#include "ccm1q_raw.h"
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern _UNKNOWN cost_threshold_table __asm__("DAT_004a4a28");
int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");

int __cdecl cost_threshold(int signed_kind, int signed_marker)
{
  return weighted_cost(nullptr, (const SdsCostPairCandidate *)&cost_threshold_table + 2 * signed_kind + signed_marker);
}
