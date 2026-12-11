/* Inverse of make_unary_plus (0048b39e), from its code: the operand decayed (decay_operand),
   its arithmetic conversion code with itself (arithmetic_conversion_code); with a code the
   node converted to that kind (backend_convert_expression_type to a work type of the code's
   byte and no derivations, on the stack); none an error ("invalid type for '+'": a trap; the
   C++ dialect's pointers refused).  So the operand and the trace give the value
   (inv_make_unary_plus_member: 1, 0, or -1 for the trap's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_plus __asm__("DAT_004be690");

int inv_make_unary_plus_member(const void *node, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int decayed, code;
  if ( opt_50_dialect_plus )
    return -1;
  if ( count < 2 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)node )
    return 0;
  decayed = calls[0].value;
  if ( calls[1].kind != INV_DRIVER_ARITH_CODE || calls[1].a != decayed || calls[1].b != decayed )
    return 0;
  code = calls[1].value & 0xff;
  if ( !code )
    return -1;   /* (report_error_with_text) */
  return count == 3 && calls[2].kind == INV_DRIVER_CONVERT && calls[2].a == decayed && (calls[2].d & 0xffff) == code
         && calls[2].value == (unsigned int)value;
}
