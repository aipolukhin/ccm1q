/* Inverse of select_fpu_rule_tables (00480cfc), from its code: its nine callees in order,
   select_fpu_test_rules, _add_, _subtract_, _compare_, _multiply_, _divide_, _negate_,
   _extend_ and _push_rules, nothing else.  So the trace (each selection's record by its
   address) is a member when it is those nine in that order
   (inv_select_fpu_rule_tables_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_select_fpu_rule_tables_member(const InvDriverCall *calls, int count)
{
  static const unsigned int want[9] = {0x480d34, 0x480d5d, 0x480d90, 0x480dc3, 0x480e14, 0x480e47, 0x480e7a, 0x480e99, 0x480eb8};
  int k;
  if ( count != 9 )
    return 0;
  for ( k = 0; k < 9; ++k )
    if ( calls[k].kind != INV_DRIVER_SELECT_TABLE || calls[k].a != want[k] )
      return 0;
  return 1;
}
