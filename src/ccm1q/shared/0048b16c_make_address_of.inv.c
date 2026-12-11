/* Inverses of the unary builders make_address_of (0048b16c), make_address_of_function
   (0048b150), make_unary_plus (0048b39e), make_complement (0048b447) and the prefix
   make_increment (0048b8e7), from their code:

     make_address_of(a): the parser's address of an lvalue; decay_operand(a) must be a
       pointer, a variable is marked addressed (its entry +8 |= 0x400): the node itself;
     make_address_of_function(a): take_address(a) (0048ae77): an INDIRECT's address, or
       a struct value's ADDRESS node (0048ae42);
     make_unary_plus(a): convert(decay(a), the promotion);
     make_complement(a): an integer, x = convert(decay(a), the promotion): a non-frame
       constant x folded to ~x, else make_unary_node(COMPL 17, x, x's type);
     make_increment(a, up, prefix): make_assignment(+=, a, the int constant 1 or -1);
       postfix: a with the += on its pending list (+0x10), which the trees here do not
       carry (not inverted).

   Each inverse returns the operands the builder maps to the tree. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_pointer(const InvType *type) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");
extern void __cdecl ccm_header_base_step(const InvType *source, InvType *destination) __asm__("FUN_00486a80");

int inv_make_address_of(const InvTree *t, InvTree *out, int max)
{
  if ( !header_is_pointer(inv_inst_kind_type(t->node[t->root].kind)) )
    return 0;
  return inv_decay_operand(t, out, max);
}

/* take_address: of a read, the read INDIRECT(base_step(address), address); of a struct
   value (an operator of class 2, a conditional), the ADDRESS node 0048ae42 makes:
   make_unary_node(20, value, make_pointer_type(value's type)) */
int inv_make_address_of_function(const InvTree *t, InvTree *out, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  const InvType *p = inv_inst_kind_type(n->kind);
  InvType v;
  InvTree a;
  int k, count = 0;
  if ( max < 1 || !header_is_pointer(p) )
    return 0;
  if ( n->opcode == OP_ADDRESS && n->left >= 0 )
  {
    InvType source = *inv_inst_kind_type(t->node[n->left].kind), pointer = *p;
    if ( inv_make_variable_node_is_pointer_to(&pointer, &source) )
      inv_make_binary_folded_subtree(t, n->left, &out[count++]);
  }
  if ( count >= max )
    return count;
  ccm_header_base_step(p, &v);
  if ( (k = inv_inst_type_kind(&v)) < 0 )
    return 0;
  a = *t;
  a.root = inv_inst_tree_add(&a, OP_INDIRECT, k, 0, a.root, -1);
  if ( a.root < 0 )
    return count;
  out[count++] = a;
  return count;
}

static int decayed_sources(const InvTree *sources, int n, InvTree *out, int max)
{
  int i, count = 0;
  for ( i = 0; i < n && count < max; ++i )
    count += inv_decay_operand(&sources[i], out + count, max - count);
  return count;
}

int inv_make_unary_plus(const InvTree *t, InvTree *out, int max)
{
  static InvTree *sources;
  if ( !sources )
    sources = inv_chain_trees(256);
  int n = inv_backend_convert_expression_type_widening(t, t->root, t->node[t->root].kind, sources, 256);
  return decayed_sources(sources, n, out, max);
}

int inv_make_complement(const InvTree *t, InvTree *out, int max)
{
  static InvTree *sources;
  if ( !sources )
    sources = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  InvTree x;
  int m;
  if ( !ccm_header_is_integer(inv_inst_kind_type(n->kind)) )
    return 0;
  if ( n->opcode == OP_CONST && !(n->flags & 8) )
  {
    x = *t;
    x.node[x.root].value = ~n->value;   /* ~ is its own inverse */
  }
  else if ( n->opcode == OP_COMPL && n->left >= 0 && t->node[n->left].kind == n->kind )
    inv_make_binary_folded_subtree(t, n->left, &x);
  else
    return 0;
  m = inv_backend_convert_expression_type_widening(&x, x.root, n->kind, sources, 256);
  return decayed_sources(sources, m, out, max);
}

/* the prefix ++ (up 1) / -- (up 0): the left operands of the += whose right side is the
   int constant +1 / -1 */
int inv_make_increment(const InvTree *t, int up, InvTree *out, int max)
{
  static InvTree *lefts, *rights;
  if ( !lefts )
    lefts = inv_chain_trees(1024), rights = inv_chain_trees(1024);
  InvTree one;
  int m = inv_make_assignment(52, t, lefts, rights, 1024), i, j, count = 0;
  one.count = 0;
  one.root = inv_inst_tree_add(&one, OP_CONST, 4, up ? 1 : -1, -1, -1);
  for ( i = 0; i < m && count < max; ++i )
    if ( inv_inst_tree_matches(&rights[i], rights[i].root, &one, one.root) )
    {
      for ( j = 0; j < count && !inv_inst_tree_equal(&out[j], out[j].root, &lefts[i], lefts[i].root); ++j )
        ;
      if ( j == count )
        out[count++] = lefts[i];
    }
  return count;
}

/* make_address_of on the nodes, from its code (C, opt_50 off): the operand decayed
   (decay_operand); a decayed node that is not a pointer is the message "need pointer
   operand" and the int constant 0; a variable (opcode 9) in a register (its entry +8 flag
   0x800) the message "cannot take address of register" and the constant 0; another
   variable has its entry marked addressed (+8 |= 0x400); the value the decayed node.  So
   the trace (decay_operand's record of the operand, then the pointer test's record of the
   decayed header) gives the decayed node; the value is it
   with the variable marked (flag 0x400 before any), or a constant 0 for the two refusals
   (inv_make_address_of_node_member: 1, or 0; -1 under opt_50, its C++ step a trap stub). */
extern char opt_50_dialect_address_of __asm__("DAT_004be690");
int inv_make_address_of_node_member(const InvNode *operand, const InvNode *value, const InvDriverCall *calls, int count)
{
  InvNode *decayed;
  int constant;
  if ( opt_50_dialect_address_of )
    return -1;
  if ( count < 1 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)operand )
    return 0;
  decayed = (InvNode *)calls[0].value;
  if ( count != 2 || calls[1].kind != INV_DRIVER_IS_POINTER || calls[1].a != (unsigned int)decayed )   /* (the pointer test's record, batch 123) */
    return 0;
  if ( !calls[1].value || (decayed->opcode_0a == 9 && (((const unsigned int *)decayed->left_1c)[2] & 0x800)) )
    return value != decayed && inv_make_int_constant(value, &constant) && constant == 0;
  return value == decayed && (decayed->opcode_0a != 9 || (((const unsigned int *)decayed->left_1c)[2] & 0x400));
}
