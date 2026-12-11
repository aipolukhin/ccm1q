/* Inverse of ccm_is_address_register_id (00471155), from its code: 1 for -1 and 8..15,
   0 for every other id (its 0..7 and 16..23 cases and its default the same).

   inv_ccm_is_address_register_id_value_set_has: a value in a preimage set (bsearch over the listed values). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

int inv_ccm_is_address_register_id_value_set_has(const InvValueSet *set, int value)
{
  int listed = bsearch(&value, set->value, (unsigned int)set->count, sizeof(int), compare_ints) != 0;
  return set->except ? !listed : listed;
}

void inv_ccm_is_address_register_id(int value, InvValueSet *ids)
{
  static const int address_ids[] = {-1, 8, 9, 10, 11, 12, 13, 14, 15};
  ids->except = !value;
  ids->count = 9;
  memcpy(ids->value, address_ids, sizeof(address_ids));
}
