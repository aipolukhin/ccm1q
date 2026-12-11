/* Inverse of select_fpu_assign_tables (004812b1), from its code: select_fpu_assign_rules,
   then copy_fpu_conversion_rules, whose value is its value.  So the trace (the two
   selections' records by their addresses, the copy's value in its record) and the value
   are a member when they are those two in order and the value the copy's
   (inv_select_fpu_assign_tables_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_select_fpu_assign_tables_member(const void *value, const InvDriverCall *calls, int count)
{
  return count == 2 && calls[0].kind == INV_DRIVER_SELECT_TABLE && calls[0].a == 0x4812c6 && calls[1].kind == INV_DRIVER_SELECT_TABLE
         && calls[1].a == 0x48135e && calls[1].value == (unsigned int)value;
}
