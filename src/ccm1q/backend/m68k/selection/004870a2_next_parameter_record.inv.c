/* Inverse of next_parameter_record (004870a2), from its code: the parameter scan of
   next_member_record's inverse (00486f3a_next_member_record.inv.c): the starts whose scan
   gives a result, by inv_next_member_record_starts with member 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_next_parameter_record_starts(const void *head, const void *result, const void **starts, int max)
{
  return inv_next_member_record_starts(head, result, 0, starts, max);
}
