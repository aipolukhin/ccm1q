/* Inverse of unset_or_equal (004876c8), from its code: 1 when either value is 0 or both
   are the same.  For a given left value: 1 has every right value when left is 0, else
   0 and left; 0 has none when left is 0, else every right value but 0 and left. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_unset_or_equal(int left_value, int value, InvValueSet *right_values)
{
  right_values->count = 0;
  if ( !left_value )
  {
    right_values->except = value != 0;   /* every right value, or none */
    return;
  }
  right_values->except = !value;
  right_values->value[0] = left_value < 0 ? left_value : 0;
  right_values->value[1] = left_value < 0 ? 0 : left_value;
  right_values->count = 2;
}
