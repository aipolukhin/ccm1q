/* Inverse of ccm1q_construct_72 (0040d422, the + operator), from its code:

     a = decay_operand(first); b = decay_operand(second);
     D = arithmetic_conversion_code(a, b): both arithmetic:
       0040c8a4(72, convert(a, D), convert(b, D)) -> 0040c91a(72, ...) (make_node with
       the type of its second operand: D);
     else pointer + integer (the integer first: swapped): the integer scaled by the
       pointee's size (construct_74), a symbol plus a constant folded into its offset,
       else convert(convert(construct_72(p as an integer of its size, n'), I), p's type).

   inv_ccm1q_construct_72 returns the operand pairs: in the arithmetic branch, for the node's
   operand pairs (inv_make_binary_folded), the sources of each operand's conversion to D whose
   usual arithmetic conversion is D; in the pointer branch (pointer_branch), the pointer
   (inv_decay_operand) with the unscaled integer (inv_ccm1q_construct_74_scale_by_constant), both orders.
   Results 0040c91a folded (constants, a symbol plus a constant, (x + c1) + c2) have lost
   their operands: the caller reports them as folded. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
int inv_make_binary_folded(int opcode, const InvTree *t, InvTree *lefts, InvTree *rights, int max);
int inv_backend_convert_expression_type_arithmetic(const InvTree *b, int root, int target, InvTree *out, int max);

extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");
extern char no_pointer_scaling __asm__("DAT_004bd6d6");
int inv_ccm1q_construct_74_scale_by_constant(const InvTree *t, int c, InvTree *out, int max);
int inv_inst_pointee_kind(int kind);

/* the pointer branch: T = convert(convert(construct_72(convert_for_address(p, I), n'), I), P)
   with n' = construct_74(n, sizeof *p) (unless DAT_004bd6d6): the ADD retyped to P, its
   child marked by the address conversion (flag 4) is p as an integer, the other the
   scaled n.

   inv_ccm1q_construct_72_pointer_split gives, for split `split` of T's operands
   (inv_make_binary_folded), the pointer operands (flag 4 had or not: the conversion sets it;
   each through inv_decay_operand) and the integer operands (the sources of the other
   child's conversion, unscaled): construct_72(p, n) == T for every p and n, in either
   order (an integer first is swapped).  It returns 1 for a pointer split, 0 for a split
   whose first child is not the marked pointer, -1 past the last split. */
int inv_ccm1q_construct_72_pointer_split(const InvTree *t, int split, InvTree *pointers, int maxp, int *np,
                                   InvTree *integers, int maxi, int *ni)
{
  static InvTree lefts[4], rights[4], *scaled;
  if ( !scaled )
    scaled = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  int pairs, pointee = inv_inst_pointee_kind(n->kind), size, k, ms, f;
  InvTree pointer;
  *np = *ni = 0;
  if ( n->opcode != OP_ADD || pointee < 0 )
    return -1;
  pairs = inv_make_binary_folded(OP_ADD, t, lefts, rights, 4);
  if ( split >= pairs )
    return -1;
  pointer = lefts[split];
  if ( !(pointer.node[pointer.root].flags & 4) )
    return 0;              /* the pointer is the operand the address conversion marked */
  size = backend_type_size_bytes(inv_inst_kind_type(pointee));
  pointer.node[pointer.root].kind = n->kind;
  for ( f = 0; f < 2; ++f )
  {
    if ( f )
      pointer.node[pointer.root].flags &= ~4;
    *np += inv_decay_operand(&pointer, pointers + *np, maxp - *np);
  }
  ms = inv_backend_convert_expression_type_arithmetic(&rights[split], rights[split].root, rights[split].node[rights[split].root].kind, scaled, 256);
  for ( k = 0; k < ms && *ni < maxi; ++k )
    if ( no_pointer_scaling )
      integers[(*ni)++] = scaled[k];
    else
      *ni += inv_ccm1q_construct_74_scale_by_constant(&scaled[k], size, integers + *ni, maxi - *ni);
  return 1;
}

static int pointer_branch(const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree pointers[8], *integers;
  if ( !integers )
    integers = inv_chain_trees(1024);
  int split, r, np, ni, d, q, count = 0;
  if ( t->node[t->root].flags & 4 )
  {
    /* p + 0: the int sum x + 0 is x (0040c91a), retyped back to P: p itself, marked by
       the address conversion; the integer any zero constant */
    static const int zero_kinds[] = {2, 3, 4, 5};
    int kinds[64], nk = 0, b, u, qq, f, f4, set;
    InvTree zero, p = *t;
    for ( b = 0; b < 4; ++b )
      for ( u = 0; u < 2; ++u )
        for ( qq = 0; qq < 4; ++qq )
          for ( f = 0; f < 2; ++f )
            kinds[nk++] = zero_kinds[b] | (u ? 0x20 : 0) | (qq << 6) | (f ? 0x10 : 0);
    set = inv_inst_kind_set(kinds, nk);
    zero.count = 0;
    zero.root = inv_inst_tree_add(&zero, OP_CONST, set, 0, -1, -1);
    for ( f4 = 0; f4 < 2; ++f4 )
    {
      if ( f4 )
        p.node[p.root].flags &= ~4;
      np = inv_decay_operand(&p, pointers, 8);
      for ( d = 0; d < np && count + 2 <= max; ++d )
      {
        firsts[count] = pointers[d], seconds[count] = zero, ++count;
        firsts[count] = zero, seconds[count] = pointers[d], ++count;
      }
    }
  }
  for ( split = 0; (r = inv_ccm1q_construct_72_pointer_split(t, split, pointers, 8, &np, integers, 1024, &ni)) >= 0; ++split )
    for ( d = 0; d < np; ++d )
      for ( q = 0; q < ni && count + 2 <= max; ++q )
      {
        firsts[count] = pointers[d], seconds[count] = integers[q], ++count;
        firsts[count] = integers[q], seconds[count] = pointers[d], ++count;
      }
  return count;
}

/* the operands of a binary operator built from convert(a, D) and convert(b, D) (the
   usual arithmetic conversions, make_binary_converted 0040c8a4): for each split of the
   node's children (lefts[p], rights[p]), the sources of their conversions to D whose
   arithmetic_conversion_code is D and that accept takes (0: all) */
int inv_ccm1q_construct_72_arithmetic_pairs(const InvTree *lefts, const InvTree *rights, int pairs, int d, InvTree *firsts, InvTree *seconds,
                         int max, int (*accept)(const InvTree *a, const InvTree *b, const void *context), const void *context)
{
  static InvTree *as, *bs;
  if ( !as )
    as = inv_chain_trees(256), bs = inv_chain_trees(256);
  const InvType *dt = inv_inst_kind_type(d);
  int p, count = 0, na, nb, i, j, code = dt->kind_qualifiers & 0x2f;
  for ( p = 0; p < pairs; ++p )
  {
    na = inv_backend_convert_expression_type_arithmetic(&lefts[p], lefts[p].root, d, as, 256);
    nb = inv_backend_convert_expression_type_arithmetic(&rights[p], rights[p].root, d, bs, 256);
    for ( i = 0; i < na; ++i )
      for ( j = 0; j < nb && count < max; ++j )
        if ( arithmetic_conversion_code(inv_inst_kind_type(as[i].node[as[i].root].kind), inv_inst_kind_type(bs[j].node[bs[j].root].kind)) == code
             && (!accept || accept(&as[i], &bs[j], context)) )
        {
          firsts[count] = as[i];
          seconds[count] = bs[j];
          ++count;
        }
  }
  return count;
}

/* the byte-pointer branch (00485be3: a pointer to kind 0 first, swapped there from
   second): the other operand x retyped to I (a symbol to DAT_004bdb74), the result typed
   x's type X: a symbol plus a constant folded (not inverted: the offset is split
   anywhere); x a nonzero constant or not a constant: convert(convert(construct_72(
   convert_for_address(p, I), x), I), X), the int ADD retyped X; x the constant 0: p
   retyped X.  The pointer comes back as any byte pointer (its kind is dropped: a family) */
static int byte_pointer_branch(const InvTree *t, InvTree *firsts, InvTree *seconds, int count, int max)
{
  static InvTree lefts[4], rights[4];
  const InvTreeNode *n = &t->node[t->root];
  int x_kind = n->kind, pairs, p;
  if ( n->opcode == OP_CONST || n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL )
    return count;          /* (a folded symbol; a constant result) */
  if ( count + 2 <= max )
  {
    /* x the constant 0: p retyped X */
    InvTree zero, pointer = *t;
    pointer.node[pointer.root].kind = INV_KIND_RETYPED | INV_KIND_ANY_BYTE | x_kind;
    zero.count = 0;
    zero.root = inv_inst_tree_add(&zero, OP_CONST, x_kind, 0, -1, -1);
    firsts[count] = pointer, seconds[count] = zero, ++count;
    firsts[count] = zero, seconds[count] = pointer, ++count;
  }
  if ( n->opcode != OP_ADD )
    return count;
  pairs = inv_make_binary_folded(OP_ADD, t, lefts, rights, 4);
  for ( p = 0; p < pairs; ++p )
  {
    InvTree pointer = lefts[p], x = rights[p];
    int i_kind = pointer.node[pointer.root].kind, f;
    if ( !(pointer.node[pointer.root].flags & 4) || x.node[x.root].kind != i_kind
         || (x.node[x.root].opcode == OP_CONST && !(x.node[x.root].flags & 8) && !x.node[x.root].value) )
      continue;
    x.node[x.root].kind = x_kind;   /* x had the result's type */
    for ( f = 0; f < 2 && count + 2 <= max; ++f )
    {
      InvTree q = pointer;
      q.node[q.root].kind = INV_KIND_RETYPED | INV_KIND_BYTE_POINTER | i_kind;   /* retyped to I */
      if ( f )
        q.node[q.root].flags &= ~4;
      firsts[count] = q, seconds[count] = x, ++count;
      firsts[count] = x, seconds[count] = q, ++count;
    }
  }
  return count;
}

int inv_ccm1q_construct_72(const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[4], rights[4];
  const InvTreeNode *n = &t->node[t->root];
  const InvType *d = inv_inst_kind_type(n->kind);
  int pairs;
  if ( d->derivation_count )
    return byte_pointer_branch(t, firsts, seconds, pointer_branch(t, firsts, seconds, max), max);
  if ( !arithmetic_conversion_code(d, d) )
    return 0;
  pairs = inv_make_binary_folded(OP_ADD, t, lefts, rights, 4);
  return inv_ccm1q_construct_72_arithmetic_pairs(lefts, rights, pairs, n->kind, firsts, seconds, max, 0, 0);
}

/* The driver's inverse (batch 141), from its code: both operands decayed (decay_operand),
   an arithmetic conversion code (arithmetic_conversion_code) converts both and adds them
   (backend_convert_expression_type twice, make_binary_converted 72).  Without one a byte
   pointer (header_is_byte_pointer, the right one swapped left) adds a byte offset: the right
   side takes the size type (for a symbol address, opcode 12) or the integer like the pointer
   (integer_type_like), normalized (normalize_constant); a symbol reference plus an unflagged
   constant moves the reference's offset (+0x20) by it and takes the right side's type; a
   nonzero or non-constant offset adds the pointer converted for address
   (convert_for_address) by the function's own call (inline), converted back through the
   integer to the right side's type; a zero constant just retypes the pointer.  A pointer and
   an integer (ccm_header_is_integer, the integer swapped right; header_is_pointer) scale the
   integer by the pointee's size (unless no_pointer_scaling: backend_type_size_bytes,
   make_typed_constant, ccm1q_construct_74), then the same two ways; another pair is the
   "invalid type for" message (a trap stub: -1).  So the trace, parsed once, and the nodes
   after give the operands; a moved offset's word before is the one after less the constant
   (inv_ccm1q_construct_72_member: 1, or 0). */
extern unsigned int size_type_72 __asm__("DAT_004bdb74");
extern char no_pointer_scaling_72 __asm__("DAT_004bd6d6");

static int unflagged_constant_72(unsigned int opcode_flags)
{
  return opcode_flags >> 16 == 8 && !(opcode_flags & 8);
}

static int added_in_order_72(unsigned int first, unsigned int second, const InvDriverCall *calls, int count, int *at, unsigned int *value,
                             InvOffsetMove *moved)
{
  const InvDriverCall *c = calls + *at;
  unsigned int left, right, code, left_state, right_state, right_word;
  int n = count - *at, k;
  if ( n < 3 || c[0].kind != INV_DRIVER_DECAY || c[0].a != first || c[1].kind != INV_DRIVER_DECAY || c[1].a != second || c[2].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  left = c[0].value, right = c[1].value, code = c[2].value & 0xff, left_state = c[0].c, right_state = c[1].c;
  if ( c[2].a != left || c[2].b != right )
    return 0;
  if ( code )
  {
    if ( n < 6 || c[3].kind != INV_DRIVER_CONVERT || c[3].a != left || (c[3].d & 0xffff) != code || c[4].kind != INV_DRIVER_CONVERT || c[4].a != right
         || c[4].b != c[3].b || c[5].kind != INV_DRIVER_BINARY_CONVERTED || c[5].a != 72 || c[5].b != c[3].value || c[5].c != c[4].value )
      return 0;
    *value = c[5].value, *at += 6;
    return 1;
  }
  if ( n < 5 || c[3].kind != INV_DRIVER_IS_BYTE_POINTER || c[3].a != right )
    return 0;
  if ( c[3].value )
  {
    unsigned int swapped = left, swapped_state = left_state;
    left = right, right = swapped, left_state = right_state, right_state = swapped_state;
  }
  if ( c[4].kind != INV_DRIVER_IS_BYTE_POINTER || c[4].a != left )
    return 0;
  k = 5;
  if ( c[4].value )
  {
    unsigned int byte_type, offset_type;
    if ( k + 1 >= n || c[k].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[k].a != left || c[k].b != 1 || c[k + 1].kind != INV_DRIVER_NORMALIZE || c[k + 1].a != right )
      return 0;
    byte_type = c[k].value, right_word = c[k + 1].out, k += 2;   /* (the offset's word as normalized) */
    offset_type = right_state >> 16 == 12 ? size_type_72 : byte_type;
    (void)offset_type;   /* (its retyping is not read back: the inner sum may convert the offset) */
    if ( (left_state >> 16 == 12 || left_state >> 16 == 13) && unflagged_constant_72(right_state) )
    {
      moved->node = left, moved->by = right_word;
      *value = left, *at += k;
      return 1;
    }
    if ( !unflagged_constant_72(right_state) || right_word )
    {
      unsigned int sum;
      if ( k >= n || c[k].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || c[k].a != left || c[k].b != byte_type )
        return 0;
      *at += k + 1;
      if ( added_in_order_72(c[k].value, right, calls, count, at, &sum, moved) != 1 )
        return 0;
      c = calls + *at, n = count - *at;
      if ( n < 2 || c[0].kind != INV_DRIVER_CONVERT || c[0].a != sum || c[0].b != byte_type || c[1].kind != INV_DRIVER_CONVERT || c[1].a != c[0].value )
        return 0;
      *value = c[1].value, *at += 2;
      return 1;
    }
    *value = left, *at += k;
    return 1;
  }
  if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER || c[k].a != left )
    return 0;
  if ( c[k++].value )
  {
    unsigned int swapped = left, swapped_state = left_state;
    left = right, right = swapped, left_state = right_state, right_state = swapped_state;
  }
  if ( k >= n || c[k].kind != INV_DRIVER_IS_POINTER || c[k].a != left )
    return 0;
  if ( !c[k++].value )
    return -1;
  if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER || c[k].a != right )
    return 0;
  if ( !c[k++].value )
    return -1;
  {
    unsigned int pointer_type;
    if ( k >= n || c[k].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[k].a != left || c[k].b != 1 )
      return 0;
    pointer_type = c[k++].value;
    if ( !no_pointer_scaling_72 )
    {
      if ( k + 2 >= n || c[k].kind != INV_DRIVER_TYPE_SIZE || c[k + 1].kind != INV_DRIVER_TYPED_CONSTANT || c[k + 1].a != c[k].value
           || c[k + 1].b != pointer_type || c[k + 2].kind != INV_DRIVER_CONSTRUCT || c[k + 2].a != 0x40d7ed || c[k + 2].b != right
           || c[k + 2].c != c[k + 1].value )
        return 0;
      right = c[k + 2].value, right_state = c[k + 2].e, right_word = c[k + 2].out, k += 3;   /* (the product's opcode, flags and word) */
    }
    else
      right_word = c[1].value == right ? c[1].d : c[0].d;
    if ( (left_state >> 16 == 12 || left_state >> 16 == 13) && unflagged_constant_72(right_state) )
    {
      moved->node = left, moved->by = right_word;
      *value = left, *at += k;
      return 1;
    }
    {
      unsigned int sum;
      if ( k >= n || c[k].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || c[k].a != left || c[k].b != pointer_type )
        return 0;
      *at += k + 1;
      if ( added_in_order_72(c[k].value, right, calls, count, at, &sum, moved) != 1 )
        return 0;
      c = calls + *at, n = count - *at;
      if ( n < 2 || c[0].kind != INV_DRIVER_CONVERT || c[0].a != sum || c[0].b != pointer_type || c[1].kind != INV_DRIVER_CONVERT || c[1].a != c[0].value )
        return 0;
      *value = c[1].value, *at += 2;
      return 1;
    }
  }
}

int inv_ccm1q_construct_72_member(const void *first, const void *second, const void *value, const InvDriverCall *calls, int count, InvOffsetMove *moved)
{
  unsigned int got;
  int at = 0, r;
  moved->node = 0, moved->by = 0;
  r = added_in_order_72((unsigned int)first, (unsigned int)second, calls, count, &at, &got, moved);
  return r < 0 ? -1 : r == 1 && at == count && got == (unsigned int)value;
}
