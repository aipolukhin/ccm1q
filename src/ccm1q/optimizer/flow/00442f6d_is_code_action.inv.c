/* Inverse of is_code_action (00442f6d), from its code: an action's kind (+0x15) 1..4.  So
   the value gives the kinds: {1, 2, 3, 4} for 1, the others for 0 (*kinds). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_is_code_action(int value, InvValueSet *kinds)
{
  int k;
  for ( kinds->count = 4, k = 0; k < 4; ++k )
    kinds->value[k] = k + 1;
  kinds->except = !value;
}
