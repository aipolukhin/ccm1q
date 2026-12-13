#include "compiler_abi.h"
extern int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern char cost_threshold_table;
int __cdecl cost_threshold(int signed_kind, int signed_marker);

int __cdecl cost_threshold(int signed_kind, int signed_marker)
{
  return weighted_cost(0, (const SdsCostPair *)&cost_threshold_table + 2 * signed_kind + signed_marker);
}
