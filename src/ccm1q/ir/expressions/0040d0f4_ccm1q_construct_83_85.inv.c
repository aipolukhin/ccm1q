/* Inverse of ccm1q_construct_83_85 (0040d0f4, & 83, ^ 84, | 85), from its code: both
   operands decayed integers, make_binary_converted(op, a, b) (convert both to D, then
   make_binary_folded).

   inv_ccm1q_construct_83_85 returns, for an operator node of an integer kind D, the sources of
   its children's conversions to D for each split make_binary_folded may have made
   (inv_make_binary_folded, inv_ccm1q_construct_72_arithmetic_pairs). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");

static int integer_operands(const InvTree *a, const InvTree *b, const void *context)
{
  (void)context;
  return ccm_header_is_integer(inv_inst_kind_type(a->node[a->root].kind)) && ccm_header_is_integer(inv_inst_kind_type(b->node[b->root].kind));
}

int inv_ccm1q_construct_83_85(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[4], rights[4];
  const InvTreeNode *n = &t->node[t->root];
  int pairs;
  if ( (op != OP_AND && op != OP_XOR && op != OP_OR) || n->opcode != op || !ccm_header_is_integer(inv_inst_kind_type(n->kind)) )
    return 0;
  pairs = inv_make_binary_folded(op, t, lefts, rights, 4);
  return inv_ccm1q_construct_72_arithmetic_pairs(lefts, rights, pairs, n->kind, firsts, seconds, max, integer_operands, 0);
}

/* The driver's inverse (batch 121): both operands decayed (decay_operand), both integers
   (ccm_header_is_integer of the decayed left, then of the right) give make_binary_converted
   of the opcode and the two, the value its; another the "invalid type for" message (a trap
   stub: -1).  So the trace (the decays, the integer tests, the conversion's pre-order record)
   gives the operands (inv_ccm1q_construct_83_85_member: 1, or 0). */
int inv_ccm1q_construct_83_85_member(int opcode, const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count)
{
  if ( count < 3 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)left_operand || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)right_operand || calls[2].kind != INV_DRIVER_IS_INTEGER || calls[2].a != calls[0].value )
    return 0;
  if ( !calls[2].value )
    return -1;
  if ( count < 4 || calls[3].kind != INV_DRIVER_IS_INTEGER || calls[3].a != calls[1].value )
    return 0;
  if ( !calls[3].value )
    return -1;
  return count == 5 && calls[4].kind == INV_DRIVER_BINARY_CONVERTED && (int)calls[4].a == opcode && calls[4].b == calls[0].value
         && calls[4].c == calls[1].value && calls[4].value == (unsigned int)value;
}
