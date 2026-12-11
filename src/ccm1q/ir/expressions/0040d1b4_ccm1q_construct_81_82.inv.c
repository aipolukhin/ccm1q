/* Inverse of ccm1q_construct_81_82 (0040d1b4, >> 81 and << 82), from its code:

     x, c decayed, both integers; P = arithmetic_conversion_code(x, x) (the promotion);
     x' = convert(x, P), c' = convert(c, DAT_004b4b50);
     both constants: folded (a count of 32 or more: the warning "shift amount should be between
     0 and 31" (report_warning_with_value) and the count clamped); c' the constant 0: x';
     else make_node(op, x', c', P).

   inv_ccm1q_construct_81_82 returns, for a shift node of kind P, the promotion sources of x'
   (inv_backend_convert_expression_type_widening) with the integer sources of the count's conversion
   (inv_backend_convert_expression_type_any, kind sets kept). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvType shift_count_type __asm__("DAT_004b4b50");
extern char shift_amount_text_81[] __asm__("s_shift_amount_should_be_between_0_004a1cd8");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");

static int plain_constant(const InvTreeNode *n)
{
  return n->opcode == OP_CONST && !(n->flags & 8);
}

static int integer_kind(int kind, const void *context)
{
  (void)context;
  return ccm_header_is_integer(inv_inst_kind_type(kind));
}

int inv_ccm1q_construct_81_82(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree *xs, *cs;
  if ( !xs )
    xs = inv_chain_trees(256), cs = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  int nx, nc, i, j, count = 0;
  InvTree x, c;
  if ( (op != OP_RSHIFT && op != OP_LSHIFT) || n->opcode != op || n->left < 0 || n->right < 0 )
    return 0;
  if ( t->node[n->left].kind != n->kind || t->node[n->right].kind != inv_inst_type_kind(&shift_count_type) )
    return 0;
  if ( plain_constant(&t->node[n->left]) && plain_constant(&t->node[n->right]) )
    return 0;              /* folded */
  if ( plain_constant(&t->node[n->right]) && !t->node[n->right].value )
    return 0;              /* x' itself */
  inv_make_binary_folded_subtree(t, n->left, &x);
  inv_make_binary_folded_subtree(t, n->right, &c);
  nx = inv_backend_convert_expression_type_widening(&x, x.root, n->kind, xs, 256);
  nc = inv_backend_convert_expression_type_any(&c, c.root, c.node[c.root].kind, cs, 256);
  for ( j = 0; j < nc; ++j )
  {
    if ( !inv_backend_convert_expression_type_restrict_root(&cs[j], integer_kind, 0) )
      continue;
    for ( i = 0; i < nx && count < max; ++i )
    {
      firsts[count] = xs[i];
      seconds[count] = cs[j];
      ++count;
    }
  }
  return count;
}

/* The driver's inverse (batch 124), from its code: both operands
   decayed (decay_operand) integers (ccm_header_is_integer of the value, then the count; else
   the "invalid type for" message, a trap stub: -1); the value converted to its own
   arithmetic conversion code (arithmetic_conversion_code), the count to shift_count_type
   (backend_convert_expression_type).  Unless both are unflagged constants: a constant count 0
   gives the value, another count the shift node (make_node of the opcode, the two, the
   value's kind); two constants are folded: a count of 32 or more is the shift amount warning
   (a trap stub: -1); the value word shifted left (82), right logically (an unsigned kind or a
   non-negative word) or arithmetically with the sign bits filled (low_bit_masks), then
   normalized (normalize_constant), the value the value node.  So the trace (the decays, the
   tests, the code, the conversions' records with their results' opcodes, flags and words,
   the node or the normalization's pre-order record with the folded word) gives the operands
   (inv_ccm1q_construct_81_82_member: 1, or 0). */
extern unsigned char shift_count_type_81[8] __asm__("DAT_004b4b50");
extern unsigned int low_bit_masks_81[34] __asm__("DAT_004b5550");
static int unflagged_constant_member(const InvDriverCall *conversion)
{
  return conversion->e >> 16 == 8 && !(conversion->e & 8);
}
int inv_ccm1q_construct_81_82_member(int shift_opcode, const void *value_operand, const void *count_operand, const void *value, const InvDriverCall *calls,
                                     int count)
{
  unsigned int decayed_value, decayed_count, code, shifted, shift;
  const InvDriverCall *promoted, *converted;
  if ( count < 4 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)value_operand || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)count_operand || calls[2].kind != INV_DRIVER_IS_INTEGER )
    return 0;
  decayed_value = calls[0].value, decayed_count = calls[1].value;
  if ( calls[2].a != decayed_value )
    return 0;
  if ( !calls[2].value )
    return -1;
  if ( calls[3].kind != INV_DRIVER_IS_INTEGER || calls[3].a != decayed_count )
    return 0;
  if ( !calls[3].value )
    return -1;
  if ( count < 7 || calls[4].kind != INV_DRIVER_ARITH_CODE || calls[4].a != decayed_value || calls[4].b != decayed_value )
    return 0;
  code = calls[4].value & 0xff, promoted = &calls[5], converted = &calls[6];
  if ( promoted->kind != INV_DRIVER_CONVERT || promoted->a != decayed_value || (promoted->d & 0xffff) != code || converted->kind != INV_DRIVER_CONVERT
       || converted->a != decayed_count || converted->b != (unsigned int)shift_count_type_81 )
    return 0;
  if ( !unflagged_constant_member(promoted) || !unflagged_constant_member(converted) )
  {
    if ( unflagged_constant_member(converted) && !converted->out )
      return count == 7 && (unsigned int)value == promoted->value;
    return count == 8 && calls[7].kind == INV_DRIVER_MAKE_NODE && (int)calls[7].a == shift_opcode && calls[7].b == promoted->value
           && calls[7].c == converted->value && calls[7].d == promoted->b && calls[7].value == (unsigned int)value;
  }
  shift = converted->out;
  if ( shift >= 32 )   /* (the warning, the count taken mod 64 as signed, then above 32 to 32, below 0 to 0) */
  {
    int clamped = (int)shift % 64;
    if ( count < 9 || calls[7].kind != INV_DRIVER_WARNING_VALUE || calls[7].a != (unsigned int)shift_amount_text_81 || calls[7].b != 31 )
      return 0;
    shift = clamped < 0 ? 0 : clamped > 32 ? 32 : (unsigned int)clamped;
    ++calls, --count;   /* (the warning's record) */
  }
  if ( shift_opcode == 82 )   /* (the machine's shift takes the count mod 32: 32 shifts by 0) */
    shifted = promoted->out << (shift & 31);
  else if ( (code & 0x20) || !(promoted->out & 0x80000000u) )
    shifted = promoted->out >> (shift & 31);
  else
    shifted = (unsigned int)((int)promoted->out >> (shift & 31)) | ~low_bit_masks_81[32 - shift];
  return count == 8 && calls[7].kind == INV_DRIVER_NORMALIZE && calls[7].a == promoted->value && calls[7].d == shifted
         && (unsigned int)value == promoted->value;
}

/* the generating direction: a shift's left operand converted to a kind other than its promotion (construct_81_82 converts
   x to P = arithmetic_conversion_code(x, x) and nothing else) is the source's own cast: 1 when the conversion at `left`
   (CONVERT 25 without the cast flag) under the shift is one (`(unsigned) c >> 1` of an unsigned char: LSR.L, where the
   promotion's int gives ASR.L).  O(1) */
int inv_ccm1q_construct_81_82_explicit(const InvTree *t, int left)
{
  const InvTreeNode *c = &t->node[left];
  if ( c->opcode != OP_CONVERT || (c->flags & 0x100) || c->left < 0 || !inv_inst_kind_type(t->node[c->left].kind) )
    return 0;
  return inv_backend_convert_expression_type_promoted_kind(t->node[c->left].kind) != c->kind;
}

/* the generating direction: a shift's count is converted to shift_count_type (DAT_004b4b50, c' = convert(c, ..)), so
   a constant count has that kind (switch gen_shift_count_kind): crunch 00421eaf rewrites ASSIGN(r, op(a, b)) into
   op=(ASSIGN(r, a), b) only when a's and b's classes are equal (the count's `LSL.B #3,D7` computing in the
   destination's register, `FifoAvail = NC[23] << 3`; traced: the original compiler trace
   analysis/phase12/traces/shift-count-v1.txt).  The kind, -1 none.  O(1) */
int inv_ccm1q_construct_81_82_count_kind(void)
{
  return inv_rules_off("gen_shift_count_kind") ? -1 : inv_inst_type_kind(&shift_count_type);
}
