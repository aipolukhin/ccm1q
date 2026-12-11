/* Inverse of is_small_scale (004711e9), from its code: 1 for -4, -2, -1, 1, 2, 4.  So the
   value gives those (1) or every other number (0) (*values). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_is_small_scale(int value, InvValueSet *values)
{
  static const int scales[6] = {-4, -2, -1, 1, 2, 4};
  int k;
  for ( values->count = 6, k = 0; k < 6; ++k )
    values->value[k] = scales[k];
  values->except = !value;
}
