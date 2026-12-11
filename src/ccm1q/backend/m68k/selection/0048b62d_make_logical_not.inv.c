/* Inverse of make_logical_not (0048b62d, unary !), from its code:

     a = decay_operand(operand);
     a scalar (00485cd7: arithmetic or pointer):
       a non-frame constant: retyped int, value !nonzero (0048b53d);
       an LNOT node (18): its +0x24 word flipped in place (1: !x, 0: !!x);
       a comma (49): its right operand negated, the comma retyped to it;
       a conditional (96/97): both arms negated;
       else make_unary_node(LNOT, a, int) with +0x24 = 1;
     else "cannot test non-scalar type" and a constant 0.

   inv_make_logical_not returns the operands make_logical_not maps to the tree: for an
   LNOT with +0x24 = 1, its operand when no other branch takes it (each through
   inv_decay_operand); for an LNOT, the LNOT with the word flipped; for a comma, the comma
   of the right operand's preimages (retyped to them).  Folded constants (any nonzero
   value gives 0) and conditionals are not inverted. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl scalar_type(const InvType *type) __asm__("FUN_00485cd7");
extern InvType int_type __asm__("DAT_004b4b68");

int inv_make_logical_not(const InvTree *t, InvTree *out, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  int count = 0;
  if ( max < 1 )
    return 0;
  if ( n->opcode == OP_LNOT && n->left >= 0 && n->kind == inv_inst_type_kind(&int_type) )
  {
    const InvTreeNode *c = &t->node[n->left];
    /* the flipped LNOT */
    out[count] = *t;
    out[count].node[out[count].root].value ^= 1;
    ++count;
    if ( n->value == 1 && scalar_type(inv_inst_kind_type(c->kind)) && !(c->opcode == OP_CONST && !(c->flags & 8))
         && c->opcode != OP_LNOT && c->opcode != 49 && c->opcode != 96 && c->opcode != 97 )
    {
      InvTree operand;
      inv_make_binary_folded_subtree(t, n->left, &operand);
      count += inv_decay_operand(&operand, out + count, max - count);
    }
    return count;
  }
  if ( n->opcode == 49 && n->left >= 0 && n->right >= 0 )
  {
    static InvTree rights[16];
    InvTree right;
    int m, k;
    inv_make_binary_folded_subtree(t, n->right, &right);
    m = inv_make_logical_not(&right, rights, 16);
    for ( k = 0; k < m && count < max; ++k )
    {
      InvTree c;
      int l, r;
      if ( !scalar_type(inv_inst_kind_type(rights[k].node[rights[k].root].kind)) )
        continue;
      c.count = 0;
      l = inv_make_binary_folded_tree_copy_into(&c, t, n->left);
      r = inv_make_binary_folded_tree_copy_into(&c, &rights[k], rights[k].root);
      c.root = inv_inst_tree_add(&c, 49, rights[k].node[rights[k].root].kind, n->value, l, r);
      if ( c.root >= 0 && l >= 0 && r >= 0 )
      {
        c.node[c.root].flags = n->flags;
        out[count++] = c;
      }
    }
  }
  return count;
}

/* The node inverse of make_logical_not (the layered inversion), from its code: the
   operand decayed (decay_operand) to a node a; not scalar: a message and the constant 0;
   a CONST without flag 8: made kind 4 without derivations, valued 1 when it was zero
   (constant_is_nonzero) else 0; an 18: its third flipped; a comma (49): its right made the
   logical not of it (recursively), the comma's type that one's; a conditional (96/97):
   both arms so, the type the true arm's; another node: make_unary_node(18, a, int) with
   third 1 (a type with derivation kind 0x10 first goes to 0045d2cd, not in the build).
   So a result gives the ways (the node a before; the operand among decay_operand's
   preimages of a):
   1  a folded CONST (kind 4, no derivations, value 0 or 1): a the same node, its type
      any scalar's (lost), its value nonzero for it (result 0) or zero (result 1);
   2  an 18 (scalar type): a the same node with the third flipped;
   4  a new 18 (make_unary_node's node of the int type, third 1): a its left (scalar, of
      no opcode handled in place, no kind 0x10 derivation): *decayed;
   8  a comma whose type is its right's, the right a result (ways != 0): a the comma with
      the right before (that result's preimage), its type lost (a scalar's);
   16 a conditional so, both arms results;
   32 the constant 0 (a not scalar: lost).  Their bits, -1 for the opt_50 dialect. */
extern char opt_50_dialect_not __asm__("DAT_004be690");
extern int __cdecl derivation_has_kind16_not(const void *node) __asm__("FUN_0042f5bd");

int inv_make_logical_not_node(const InvNode *result, unsigned int *decayed)
{
  int op = (signed char)result->opcode_0a, ways = 0, opcode, value;
  unsigned int left;
  InvType type;
  if ( opt_50_dialect_not )
    return -1;
  if ( op == 8 && !(result->flags_08 & 8) && result->type.kind_qualifiers == 4 && !result->type.derivation_count && result->left_1c <= 1 )
    ways |= 1;
  if ( op == 18 && scalar_type(&result->type) )
    ways |= 2;
  if ( inv_make_unary_node(result, &opcode, &left, &type) && opcode == 18 && result->third_24 == 1 && !memcmp(&type, &int_type, sizeof(type)) && left )
  {
    const InvNode *a = (const InvNode *)left;
    int a_op = (signed char)a->opcode_0a;
    if ( scalar_type(&a->type) && !(a_op == 8 && !(a->flags_08 & 8)) && a_op != 18 && a_op != 49 && a_op != 96 && a_op != 97 && !derivation_has_kind16_not(a) )
      ways |= 4, *decayed = left;
  }
  if ( op == 49 && result->right_20 && !memcmp(&result->type, (const InvType *)result->right_20, sizeof(InvType))
       && inv_make_logical_not_node((const InvNode *)result->right_20, &left) > 0 )
    ways |= 8;
  if ( (op == 96 || op == 97) && result->right_20 && result->third_24 && !memcmp(&result->type, (const InvType *)result->right_20, sizeof(InvType))
       && inv_make_logical_not_node((const InvNode *)result->right_20, &left) > 0 && inv_make_logical_not_node((const InvNode *)result->third_24, &left) > 0 )
    ways |= 16;
  if ( inv_make_int_constant(result, &value) && !value )
    ways |= 32;
  return ways;
}
