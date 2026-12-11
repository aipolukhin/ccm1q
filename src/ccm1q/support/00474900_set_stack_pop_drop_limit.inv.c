/* Inverse of set_stack_pop_drop_limit (00474900), from its code: stack_pop_drop_limit set to
   the limit, which is the value.  So the value is the limit (inv_set_stack_pop_drop_limit: 1
   when the word after is it, 0 else); the word before any. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_stack_pop_drop_limit(int limit_after, int value, int *limit)
{
  *limit = value;
  return limit_after == value;
}
