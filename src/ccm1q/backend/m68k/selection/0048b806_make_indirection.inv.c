/* Inverse of make_indirection (0048b806, unary *), from its code:

     a = decay_operand(operand);
     a a pointer (header_is_pointer): v = base_step(a's type); v with a derivation (or a
       C++ / sized object): make_unary_node(INDIRECT 19, a, v), else "cannot access zero
       sized object" and a constant 0;
     else "need pointer operand" and a constant 0.

   make_unary_node keeps a as it is (the INDIRECT's child), so inv_make_indirection
   returns, for an INDIRECT whose kind is base_step of its child's pointer kind, the
   operands decay_operand maps to the child (inv_decay_operand). The error results are
   not inverted. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_pointer(const InvType *type) __asm__("FUN_00485bb3");
extern void __cdecl ccm_header_base_step(const InvType *source, InvType *destination) __asm__("FUN_00486a80");

int inv_make_indirection(const InvTree *t, InvTree *out, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  const InvType *a;
  InvType v;
  InvTree child;
  if ( n->opcode != OP_INDIRECT || n->left < 0 )
    return 0;
  a = inv_inst_kind_type(t->node[n->left].kind);
  if ( !header_is_pointer(a) )
    return 0;
  ccm_header_base_step(a, &v);
  if ( inv_inst_type_kind(&v) != n->kind )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &child);
  return inv_decay_operand(&child, out, max);
}

/* The node inverse of make_indirection (the layered inversion), from its code: the operand
   decayed (decay_operand) to a; a pointer (header_is_pointer) whose pointee v (base_step
   of its type) has a derivation or a size (sizeof_units; the opt_50 dialect's 0042f647, not
   in the build: -1) gives make_unary_node(19, a, v); else a message and the constant 0.
   So a result gives the ways: 1 an INDIRECT as make_unary_node leaves it whose type is the
   base step of its left's, the left a pointer, the pointee with a derivation or a size:
   *decayed the left (the operand among decay_operand's preimages of it,
   inv_decay_operand_node); 2 the constant 0: an operand whose decay is no pointer, or a
   pointer to a zero-sized object (lost). */
extern char opt_50_dialect_indirection __asm__("DAT_004be690");
extern int __cdecl derivation_kind_indirection(const InvType *type) __asm__("FUN_004856d0");
extern int __cdecl sizeof_units_indirection(const InvType *type) __asm__("FUN_0048656a");

int inv_make_indirection_node(const InvNode *result, unsigned int *decayed)
{
  int opcode, ways = 0, value;
  unsigned int left;
  InvType type, step;
  if ( opt_50_dialect_indirection )
    return -1;
  if ( inv_make_unary_node(result, &opcode, &left, &type) && opcode == 19 && left && header_is_pointer((const InvType *)left) )
  {
    ccm_header_base_step((const InvType *)left, &step);
    if ( !memcmp(&step, &result->type, sizeof(step)) && (derivation_kind_indirection(&step) || sizeof_units_indirection(&step)) )
      ways |= 1, *decayed = left;
  }
  if ( inv_make_int_constant(result, &value) && !value )
    ways |= 2;
  return ways;
}
