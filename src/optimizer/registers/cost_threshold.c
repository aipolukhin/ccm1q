#include "compiler_abi.h"

int weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern const SdsCostPair cost_threshold_table[];
int cost_threshold(int signed_kind, int signed_marker)
{
  return weighted_cost(0, &cost_threshold_table[2 * signed_kind + signed_marker]);
}
