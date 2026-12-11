/* Inverse of make_negate (0048b28d), from its code:

     a = decay_operand(node); K = arithmetic_conversion_code(a, a) (the promotion);
     b = backend_convert_expression_type(a, K);
     b a constant (not a frame offset): its value negated, b returned;
     else: make_unary_node(NEG 16, b, b's type).

   inv_make_negate returns the operands with make_negate(operand) == the tree: for a NEG
   node of its operand's type, the sources of the promotion of that operand; for a
   constant, the sources of the promotion of the constant of the negated value. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_backend_convert_expression_type_widening(const InvTree *b, int root, int target, InvTree *out, int max);
int inv_backend_convert_expression_type_promoted_kind(int kind);

/* a kind's code as arithmetic_conversion_code returns it: the kind with its unsigned bit */
static int kind_code(int kind)
{
  return inv_inst_kind_type(kind)->kind_qualifiers & 0x2f;
}

int inv_make_negate(const InvTree *t, InvTree *out, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  if ( n->opcode == OP_NEG && n->left >= 0 && t->node[n->left].kind == n->kind && inv_backend_convert_expression_type_promoted_kind(n->kind) == kind_code(n->kind) )
    return inv_backend_convert_expression_type_widening(t, n->left, n->kind, out, max);
  if ( n->opcode == OP_CONST && !(n->flags & 8) && inv_backend_convert_expression_type_promoted_kind(n->kind) == kind_code(n->kind)
       && !inv_inst_kind_type(n->kind)->derivation_count && (kind_code(n->kind) & 0xf) >= 2 && (kind_code(n->kind) & 0xf) <= 5 )
  {
    InvTree c;
    c.count = 0;
    c.root = inv_inst_tree_add_like(&c, n, -1, -1);
    c.node[c.root].value = -n->value;
    return inv_backend_convert_expression_type_widening(&c, c.root, n->kind, out, max);
  }
  if ( n->opcode == OP_CONST && !(n->flags & 8) && !inv_inst_kind_type(n->kind)->derivation_count
       && (kind_code(n->kind) & 0xf) >= 6 && (kind_code(n->kind) & 0xf) <= 8 && inv_backend_convert_expression_type_promoted_kind(n->kind) == kind_code(n->kind) )
  {
    /* a floating constant: negated by its sign bit, the first (high) word (0048f954) */
    InvTree c;
    c.count = 0;
    c.root = inv_inst_tree_add_like(&c, n, -1, -1);
    c.node[c.root].value = (int)((unsigned int)n->value ^ 0x80000000u);
    return inv_backend_convert_expression_type_widening(&c, c.root, n->kind, out, max);
  }
  return 0;
}

/* The driver's inverse (batch 122): the operand decayed (decay_operand), its own arithmetic
   conversion code (arithmetic_conversion_code of it and itself; 0 gives the "invalid type
   for" message, a trap stub: -1), converted to that kind (backend_convert_expression_type);
   a non-constant or flagged result is negated by a node (make_unary_node 0x10 of it, its
   type), a constant is negated in place: a floating kind (ccm_header_is_floating of the kind
   given to the conversion) by negate_fp of its words, another by its word's negation, then
   normalized (normalize_constant); the value the converted node.  So the trace gives the
   operand (inv_make_negate_member: 1, or 0). */
int inv_make_negate_member(const void *operand, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int decayed, converted, code;
  if ( count < 2 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)operand || calls[1].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  decayed = calls[0].value, code = calls[1].value & 0xff;
  if ( calls[1].a != decayed || calls[1].b != decayed )
    return 0;
  if ( !code )
    return -1;
  if ( count < 4 || calls[2].kind != INV_DRIVER_CONVERT || calls[2].a != decayed || (calls[2].d & 0xffff) != code )
    return 0;
  converted = calls[2].value;
  if ( calls[2].e >> 16 != 8 || (calls[2].e & 8) )
    return count == 4 && calls[3].kind == INV_DRIVER_MAKE_UNARY && calls[3].a == 0x10 && calls[3].b == converted && calls[3].c == converted
           && calls[3].value == (unsigned int)value;
  if ( calls[3].kind != INV_DRIVER_IS_FLOATING || calls[3].a != calls[2].b || (unsigned int)value != converted )
    return 0;
  if ( calls[3].value )
    return count == 6 && calls[4].kind == INV_DRIVER_NEGATE_FP && calls[4].a == converted + 28 && calls[4].b == converted + 28
           && calls[5].kind == INV_DRIVER_NORMALIZE && calls[5].a == converted;
  return count == 5 && calls[4].kind == INV_DRIVER_NORMALIZE && calls[4].a == converted && calls[4].d == -calls[2].out;
}
