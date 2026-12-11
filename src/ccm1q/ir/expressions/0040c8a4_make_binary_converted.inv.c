/* Inverse of make_binary_converted (0040c8a4), from its code: both operands decayed
   (decay_operand), their arithmetic conversion code (arithmetic_conversion_code) the kind of
   a type without derivations, the second then the first converted to it
   (backend_convert_expression_type), make_binary_folded of the opcode and the two; the value
   its.  So the trace (the two decays, the code, the conversions with the type's first word
   at their entry, the fold's pre-order record) gives the operands and the value
   (inv_make_binary_converted_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_binary_converted_member(int opcode, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int a, b, code;
  if ( count != 6 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)first || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)second || calls[2].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  a = calls[0].value, b = calls[1].value, code = calls[2].value;
  if ( calls[2].a != a || calls[2].b != b )
    return 0;
  if ( calls[3].kind != INV_DRIVER_CONVERT || calls[3].a != b || (calls[3].d & 0xffff) != (code & 0xff) || calls[4].kind != INV_DRIVER_CONVERT
       || calls[4].a != a || calls[4].b != calls[3].b )
    return 0;
  return calls[5].kind == INV_DRIVER_BINARY_FOLDED && (int)calls[5].a == opcode && calls[5].b == calls[4].value && calls[5].c == calls[3].value
         && calls[5].value == (unsigned int)value;
}

/* the generating direction: a binary operator's operand.  make_binary_converted converts each operand to the
   operator's arithmetic type once (backend_convert_expression_type 00489c3c; ccm1q_construct_72 0040d422 and
   ccm1q_construct_83_85 0040d0f4 convert before it, its own conversion then the identity), so below that conversion a
   conversion of the same family to a smaller type over a call's value is the source's own cast (inv_make_assignment_explicit's
   test, convert_for_assignment's one conversion alike): the recorded example's `hex_bcd((unsigned char) atoi(rem_buf + 2) -
   2000)`, MOVEQ #0,D1 / MOVE.B D0,D1 / MOVE.L D1,A0 / PEA -0x7D0(A0) where the uncast sum moves D0 whole.  A read
   narrowed there is opt_fold's or opt_freq's low part (inverse_gen's narrowed_read), a product's narrowing
   ccm1q_construct_74's half-width operand: their own rules.  Traced: the original compiler trace
   analysis/phase12/traces/narrow-operand-v1.txt.  The node below `operand` to mark, -1 none.  O(1) */
int inv_make_binary_converted_explicit(const InvTree *t, int operand)
{
  const InvTreeNode *x = operand >= 0 ? &t->node[operand] : 0, *b;
  if ( !x || x->opcode != OP_CONVERT || (x->flags & 0x100) || x->left < 0 || (b = &t->node[x->left])->opcode != OP_CONVERT
       || (b->flags & 0x100) || b->left < 0 || (t->node[b->left].opcode != OP_CALL && t->node[b->left].opcode != OP_ARGUMENT_SEQUENCE)
       || inv_rules_off("make_binary_converted_cast") )
    return -1;
  return inv_make_assignment_explicit(t, operand);
}
