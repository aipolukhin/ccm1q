/* Inverse of convert_for_address (00489c15), from its code: address_conversion set, then
   backend_convert_expression_type of the node and the type; the value its.  So the trace (the
   conversion's pre-order record, with address_conversion 1 at its entry) gives the node and
   the type (inv_convert_for_address_member: 1, or 0; address_conversion before is lost). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_convert_for_address_member(const void *node, const void *type, const void *value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_CONVERT && calls[0].a == (unsigned int)node && calls[0].b == (unsigned int)type && calls[0].c == 1
         && calls[0].value == (unsigned int)value;
}
