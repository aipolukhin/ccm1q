/* Inverse of make_complement (0048b447), from its code: the operand decayed (decay_operand),
   its own arithmetic conversion code (arithmetic_conversion_code of it and itself) an integer
   kind (ccm_header_is_integer), else the "invalid type for" message (a trap stub: -1); it is
   converted to that kind (backend_convert_expression_type); a non-constant or flagged result
   is complemented by a node (make_unary_node 0x11 of it, its type), a constant has its word
   complemented and is normalized (normalize_constant), the value the converted node.  So the
   trace (the decay, the code, the test, the conversion's record with its result's opcode,
   flags and word, the unary node or the normalization's pre-order record with the word at
   its entry) gives the operand (inv_make_complement_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_complement_member(const void *node, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int decayed, converted, code;
  if ( count < 2 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)node || calls[1].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  decayed = calls[0].value, code = calls[1].value & 0xff;
  if ( calls[1].a != decayed || calls[1].b != decayed )
    return 0;
  if ( !code )
    return -1;
  if ( count < 3 || calls[2].kind != INV_DRIVER_IS_INTEGER || calls[2].a != decayed )
    return 0;
  if ( !calls[2].value )
    return -1;
  if ( count != 5 || calls[3].kind != INV_DRIVER_CONVERT || calls[3].a != decayed || (calls[3].d & 0xffff) != code )
    return 0;
  converted = calls[3].value;
  if ( calls[3].e >> 16 != 8 || (calls[3].e & 8) )
    return calls[4].kind == INV_DRIVER_MAKE_UNARY && calls[4].a == 0x11 && calls[4].b == converted && calls[4].c == converted
           && calls[4].value == (unsigned int)value;
  return calls[4].kind == INV_DRIVER_NORMALIZE && calls[4].a == converted && calls[4].d == ~calls[3].out && (unsigned int)value == converted;
}
