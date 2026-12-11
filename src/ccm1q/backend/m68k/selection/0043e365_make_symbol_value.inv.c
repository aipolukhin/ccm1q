/* Inverse of make_symbol_value (0043e365), from its code: make_symbol_reference of the three
   arguments, then make_indirection of it; the value the indirection.  So the trace (the
   reference's pre-order record and make_indirection's) gives the arguments and the value
   (inv_make_symbol_value_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_symbol_value_member(unsigned int symbol, unsigned int reference_type, unsigned int reference_offset, const void *value, const InvDriverCall *calls, int count)
{
  return count == 2 && calls[0].kind == INV_DRIVER_SYMBOL_REF && calls[0].a == symbol && calls[0].b == reference_type && calls[0].c == reference_offset
         && calls[1].kind == INV_DRIVER_MAKE_INDIRECTION && calls[1].a == calls[0].value && calls[1].value == (unsigned int)value;
}
