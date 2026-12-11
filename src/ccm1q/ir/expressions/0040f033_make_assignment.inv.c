/* Inverse of make_assignment (0040f033) for = (opcode 51), from its code:

     l = decay_operand(left); v = decay_operand(right);
     l must be a memory read (INDIRECT 19) or a register (10);
     v = 0040bcb5(l's type, v, 0): the assignment conversion, backend_convert_expression_type
       to l's type (a compatible struct (base code 10, 004871ea) is kept as it is);
     LABEL_30: unless l has side effects (0040b7cf) or v's opcode has no op-assignment
       (backend_normalized_opcodes, DAT_004bdb10), l = -l / ~l and l = l op x (also
       l = x op l for + * & ^ |; << >> only with DAT_004ac114) become the in-place or
       op-assignment node; else make_node(51, l, v, l's type).

   inv_make_assignment returns, for a make_node(51) result whose right side make_assignment
   would not have turned into an op-assignment, the left operands (inv_decay_operand of
   the left child) with the right operands (the sources of the conversion to the left's
   kind, inv_backend_convert_expression_type_any, each through inv_decay_operand; a struct right side as it is).
   For += and -= (op_assignment) the right side's conversions are inverted for each
   usual arithmetic conversion code D, and a pointer's scaling (inv_ccm1q_construct_74_scale_by_constant).
   The normalized op-assignment results and the other operators are not inverted yet. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl has_side_effects(InvNode *node) __asm__("FUN_0040b7cf");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern int __cdecl ccm_same_expression(InvNode *first, InvNode *second) __asm__("FUN_004848f7");
extern char shift_assignments_normalized __asm__("DAT_004ac114");
extern int __cdecl type_base_code(const InvType *type) __asm__("FUN_0048593d");
extern int __cdecl types_assignable(const InvType *first, const InvType *second, int mode) __asm__("FUN_004871ea");

/* whether make_assignment(51, l, v) turns into an op-assignment (LABEL_30); the built
   nodes of the result r */
static int normalized(InvNode *r)
{
  InvNode *l = (InvNode *)r->left_1c, *v = (InvNode *)r->right_20;
  int op = v->opcode_0a;
  if ( has_side_effects(l) || !backend_normalized_opcodes[op] )
    return 0;
  switch ( op )
  {
    case 16:
    case 17:
      return ccm_same_expression(l, (InvNode *)v->left_1c);
    case 81:
    case 82:
      if ( !shift_assignments_normalized )
        return 0;
      /* fall through */
    case 72:
    case 73:
    case 74:
    case 75:
    case 80:
    case 83:
    case 84:
    case 85:
      if ( ccm_same_expression(l, (InvNode *)v->left_1c) )
        return 1;
      return (op == 72 || op == 74 || op == 83 || op == 84 || op == 85) && ccm_same_expression(l, (InvNode *)v->right_20);
    default:
      return 0;
  }
}

extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
extern int __cdecl header_is_arithmetic(const InvType *type) __asm__("FUN_00485b6f");
extern int __cdecl header_is_pointer(const InvType *type) __asm__("FUN_00485bb3");
extern int __cdecl byte_pointer(const InvType *type) __asm__("FUN_00485be3");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");
extern int __cdecl nonzero(const int *value) __asm__("FUN_0048f850");
extern InvType *__cdecl integer_type_like(const InvType *type, int signed_requested) __asm__("FUN_0041fe5a");
extern void __cdecl ccm_header_base_step(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");
extern char no_pointer_scaling __asm__("DAT_004bd6d6");

struct conversion_pair
{
  const InvType *left;
  int code;
};

/* a right side kind whose usual arithmetic conversion with the left is the code */
static int converts_to(int kind, const void *context)
{
  const struct conversion_pair *c = context;
  InvType first = *c->left, second = *inv_inst_kind_type(kind);
  return arithmetic_conversion_code(&first, &second) == c->code;
}

static int of_kind(int kind, const void *context)
{
  return kind == *(const int *)context;
}

static int plain_zero(const InvTree *v)
{
  const InvTreeNode *n = &v->node[v->root];
  int words[2];
  const int *members;
  if ( n->opcode != OP_CONST || (n->flags & 8) )
    return 0;
  inv_inst_kind_set_members(n->kind, &members);   /* (a set's kinds are all integers or all floating) */
  if ( ccm_header_is_integer(inv_inst_kind_type(members[0])) )
    return !n->value;
  words[0] = n->value, words[1] = n->value2;
  return !nonzero(words);
}

/* += and -= (cases 52, 53): l op= v with v = convert(convert(right, D), l's type) for an
   integer D = arithmetic_conversion_code(l, right) (convert(right, D) for a floating D),
   a zero constant giving l itself; a pointer l: v = convert(construct_74(right, sizeof
   *l), I) unless DAT_004bd6d6, a zero right side giving l  (O(the values x their trees)) */
static int op_assignment(int op, const InvTree *t, InvTree *lefts, InvTree *rights, int max)
{
  static InvTree ls[8], *vs, *rs, decayed[8], expanded[64], unscaled[64];
  if ( !vs )
    vs = inv_chain_trees(256), rs = inv_chain_trees(256);
  static const int codes[] = {4, 0x24, 5, 0x25, 6, 7, 8};
  const InvTreeNode *n = &t->node[t->root];
  const InvType *lt = inv_inst_kind_type(n->kind);
  int nl, nv, nr, i, j, k, q, c, count = 0;
  InvTree l, v;
  inv_make_binary_folded_subtree(t, n->left, &l);
  inv_make_binary_folded_subtree(t, n->right, &v);
  nl = inv_decay_operand(&l, ls, 8);
  if ( header_is_arithmetic(lt) )
  {
    for ( c = 0; c < 7; ++c )
    {
      int d = codes[c];
      struct conversion_pair pair;
      if ( ccm_header_is_integer(inv_inst_kind_type(d)) )
      {
        /* the D-typed operand among the sources of the conversion to l's kind */
        nv = inv_backend_convert_expression_type_any(&v, v.root, n->kind, vs, 256);
        for ( i = j = 0; i < nv; ++i )
          if ( inv_backend_convert_expression_type_restrict_root(&vs[i], of_kind, &d) )
            vs[j++] = vs[i];
        nv = j;
      }
      else if ( v.node[v.root].kind == d )
        vs[0] = v, nv = 1;
      else
        nv = 0;
      pair.left = lt;
      pair.code = d;
      for ( i = 0; i < nv; ++i )
      {
        if ( vs[i].node[vs[i].root].opcode == OP_CONST && inv_value_family_of(vs[i].node[vs[i].root].kind, vs[i].node[vs[i].root].value2) )
          vs[i].node[vs[i].root].value2 |= INV_VALUE_NONZERO;   /* l op= 0 is l: 0 is not in the family */
        else if ( plain_zero(&vs[i]) )
          continue;        /* l op= 0 is l */
        nr = inv_backend_convert_expression_type_arithmetic_sets(&vs[i], vs[i].root, d, rs, 256);
        for ( j = 0; j < nr; ++j )
        {
          int nd;
          if ( !inv_backend_convert_expression_type_restrict_root(&rs[j], converts_to, &pair) )
            continue;
          nd = inv_decay_operand(&rs[j], decayed, 8);
          for ( k = 0; k < nd; ++k )
            for ( q = 0; q < nl && count < max; ++q )
              lefts[count] = ls[q], rights[count] = decayed[k], ++count;
        }
      }
    }
    return count;
  }
  {
    /* a byte pointer l (00485be3: a pointer to kind 0): l retyped to the right side's type
       (the node's), the right side to I = integer_type_like(l, 1) (a nonzero constant
       normalized): l of a byte pointer kind (the inline ones; one with a table is not
       known here), the right side retyped back to the node's kind */
    int q;
    for ( q = 0; q < 4; ++q )
    {
      int byte_kind = INV_POINTER | (q << 6);
      const InvType *bt = inv_inst_kind_type(byte_kind);
      InvType bcopy = *bt;
      if ( !byte_pointer(&bcopy) || v.node[v.root].kind != inv_inst_type_kind(integer_type_like(&bcopy, 1)) || plain_zero(&v) )
        continue;
      for ( i = 0; i < nl && count < max; ++i )
      {
        lefts[count] = ls[i];
        lefts[count].node[lefts[count].root].kind = byte_kind;
        rights[count] = v;
        rights[count].node[rights[count].root].kind = n->kind;
        ++count;
      }
    }
  }
  if ( !header_is_pointer(lt) || byte_pointer(lt) )
    return count;
  {
    int target = inv_inst_type_kind(integer_type_like(lt, 1)), size, ne, e, nu;
    InvType element;
    ccm_header_base_step(lt, &element);
    size = backend_type_size_bytes(&element);
    nv = inv_backend_convert_expression_type_any(&v, v.root, target, vs, 256);
    for ( i = 0; i < nv; ++i )
    {
      ne = inv_inst_tree_expand(&vs[i], expanded, 64);
      for ( e = 0; e < ne; ++e )
      {
        nu = no_pointer_scaling ? (unscaled[0] = expanded[e], 1) : inv_ccm1q_construct_74_scale_by_constant(&expanded[e], size, unscaled, 64);
        for ( j = 0; j < nu; ++j )
        {
          int nd;
          if ( !ccm_header_is_integer(inv_inst_kind_type(unscaled[j].node[unscaled[j].root].kind)) || plain_zero(&unscaled[j]) )
            continue;      /* a zero right side gives l */
          nd = inv_decay_operand(&unscaled[j], decayed, 8);
          for ( k = 0; k < nd; ++k )
            for ( q = 0; q < nl && count < max; ++q )
              lefts[count] = ls[q], rights[count] = decayed[k], ++count;
        }
      }
    }
  }
  return count;
}

int inv_make_assignment(int op, const InvTree *t, InvTree *lefts, InvTree *rights, int max)
{
  static InvTree ls[8], *vs, decayed[8];
  if ( !vs )
    vs = inv_chain_trees(1024);
  const InvTreeNode *n = &t->node[t->root];
  int nl, nv, i, j, k, count = 0;
  InvTree l, v;
  if ( n->opcode != op || n->left < 0 || n->right < 0 )
    return 0;
  if ( t->node[n->left].opcode != OP_INDIRECT && t->node[n->left].opcode != OP_REG )
    return 0;
  if ( n->kind != t->node[n->left].kind )
    return 0;              /* make_node takes the left's type */
  if ( op == 52 || op == 53 )
    return op_assignment(op, t, lefts, rights, max);
  if ( op != OP_ASSIGN )
    return 0;
  if ( normalized(inv_inst_tree_build(t, t->root)) )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &l);
  inv_make_binary_folded_subtree(t, n->right, &v);
  nl = inv_decay_operand(&l, ls, 8);
  nv = inv_backend_convert_expression_type_any(&v, v.root, n->kind, vs, 1024);
  if ( type_base_code(inv_inst_kind_type(n->kind)) == 10 && nv < 1024
       && types_assignable(inv_inst_kind_type(n->kind), inv_inst_kind_type(v.node[v.root].kind), 0) )
    vs[nv++] = v;          /* a compatible struct: kept as it is */
  for ( j = 0; j < nv; ++j )
  {
    int nd = inv_decay_operand(&vs[j], decayed, 8);
    for ( k = 0; k < nd; ++k )
      for ( i = 0; i < nl && count < max; ++i )
      {
        lefts[count] = ls[i];
        rights[count] = decayed[k];
        ++count;
      }
  }
  return count;
}

/* The trace inverse of make_assignment, from its code, its own recursion (a direct call: its
   records inline) parsed once in the code's order.  Both sides decayed (decay_operand: their
   opcodes, flags and words), their types copied on the stack (left, right; a common type
   there too: each work type bound by its first record).  A void right side (header_is_void
   of the right's type) and a left side not a memory read (19) or register (10) are reported
   (traps).  = (51): the assignment conversion
   (convert_for_assignment to the left's type; none: a 0 constant); unless the left side has
   effects (has_side_effects) or the right's opcode has no op-assignment
   (backend_normalized_opcodes), l = -l / ~l (16, 17) and l = l op x (also l = x op l for + *
   & ^ |; << >> with shift_assignments_normalized) by ccm_same_expression become the
   normalized node (make_unary_node / make_node) converted to the left's type; else
   make_node(51, l, r, the left's type).  += -= (52, 53): the arithmetic conversion code; none:
   a pointer left (header_is_pointer; else a trap) scaled by an integer (integer_type_like
   signed, header_is_byte_pointer: a byte pointer's right side retyped and normalized, the
   left retyped to the right's; else header_is_integer of the right (else a trap), a constant
   0 the left itself, the right times the element's size (backend_type_size_bytes,
   make_typed_constant, ccm1q_construct_74) converted unless no_pointer_scaling); with a code
   the right converted to the common type, a constant 0 (header_is_integer, nonzero) the left
   itself, an integer one converted to the left's type again.  *= /= %= (54..56; %= of
   integers only): the code (none a trap), the right converted to the left's type (*= of an
   integer, or the same signedness and not wider: backend_type_size_bytes) or its own or the
   common type; a constant right: 0 the left := 0 for *= (else a trap), 1 the left itself (%=
   the left := 0), *= of a simple left as l = l * c (copy_expression_tree, ccm1q_construct_74)
   or of a memory read by a power of two (power_of_two) l <<= n, an unsigned left's /= %= by
   a power of two l >>= n / l &= c - 1; a floating 0 (nonzero) likewise.  <<= >>= (67, 68):
   integers (else traps), the count converted to the shift count type, a constant 0 the left
   itself.  &= ^= |= (69..71): integers, the right converted to the left's type, a 0 the left
   (&=: the left := 0), &= of the type's full mask (backend_type_size_bytes, bits unless a bit
   field: header_is_bit_field, low_bit_masks) the left.  Each other case make_node of the
   opcode.  So the opcode, the operands and the trace give the value
   (inv_make_assignment_member: 1, 0, or -1 for a trap's path and the C++ dialect). */
extern char opt_50_dialect_assignment_node __asm__("DAT_004be690");
extern unsigned char backend_opcode_class_flags_assignment[98] __asm__("DAT_004bd5a0");
extern int low_bit_masks_assignment[34] __asm__("DAT_004b5550");
extern InvType shift_count_type_assignment __asm__("DAT_004b4b50");

typedef struct { unsigned int pointer[3]; } AssignmentFrame;   /* (the left, right and common work types on the stack: 0 unbound) */

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int bound(unsigned int *pointer, unsigned int value)
{
  if ( !*pointer )
    *pointer = value;
  return *pointer == value;
}

/* a record of a work type: its first argument the type, bound */
static int work_record(const InvDriverCall *calls, int count, int k, int kind, unsigned int *type)
{
  return k < count && calls[k].kind == kind && bound(type, calls[k].a);
}

static int made_node(const InvDriverCall *calls, int count, int k, int opcode, unsigned int left, unsigned int right, unsigned int *type)
{
  return record_is(calls, count, k, INV_DRIVER_MAKE_NODE, (unsigned int)(opcode & 0xff)) && calls[k].b == left && calls[k].c == right && bound(type, calls[k].d);
}

/* a conversion record: the node, the type (bound); its result's opcode, flags and word */
static int conversion(const InvDriverCall *calls, int count, int k, unsigned int node, unsigned int *type, unsigned int *result, int *plain, unsigned int *word)
{
  if ( !record_is(calls, count, k, INV_DRIVER_CONVERT, node) || !bound(type, calls[k].b) )
    return 0;
  *result = calls[k].value, *plain = calls[k].e >> 16 == 8 && !(calls[k].e & 8), *word = calls[k].out;
  return 1;
}

static int assigned(int opcode, unsigned int raw_left, unsigned int raw_right, const InvDriverCall *calls, int count, int *at, unsigned int *value)
{
  AssignmentFrame frame = {{0, 0, 0}};
  unsigned int *left_type = &frame.pointer[0], *right_type = &frame.pointer[1], *common_type = &frame.pointer[2];
  unsigned int left, left_word, right, right_word, converted_right, right_left, right_right, normalized, pointer_integer, word, mask;
  unsigned int left_kind, right_kind, inner, product, copy;
  int k = *at, left_opcode, right_plain, plain, code, right_opcode, got, bits;
  if ( !record_is(calls, count, k, INV_DRIVER_DECAY, raw_left) || !record_is(calls, count, k + 1, INV_DRIVER_DECAY, raw_right) )
    return 0;
  left = calls[k].value, left_opcode = (int)(calls[k].c >> 16), left_word = calls[k].d;
  right = calls[k + 1].value, right_plain = calls[k + 1].c >> 16 == 8 && !(calls[k + 1].c & 8), right_word = calls[k + 1].d, k += 2;
  if ( !work_record(calls, count, k, INV_DRIVER_IS_VOID, right_type) )
    return 0;
  if ( calls[k++].value )
    return -1;   /* (incompatible type: ccm_raw_template_message) */
  if ( left_opcode != 19 && left_opcode != 10 )
    return -1;   /* (invalid left side: ccm_raw_template_message) */
  switch ( opcode )
  {
    case 51:
      if ( k >= count || calls[k].kind != INV_DRIVER_ASSIGNMENT_CONVERSION || !bound(left_type, calls[k].a) || calls[k].b != right || calls[k].c != 0 )
        return 0;
      converted_right = calls[k++].value;
      if ( !converted_right )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, 0) )
          return 0;
        *at = k + 1, *value = calls[k].value;
        return 1;
      }
      right_opcode = (signed char)((const InvNode *)converted_right)->opcode_0a;
      right_left = ((const InvNode *)converted_right)->left_1c, right_right = ((const InvNode *)converted_right)->right_20;
      if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, left) )
        return 0;
      normalized = (unsigned char)backend_normalized_opcodes[right_opcode];
      if ( calls[k++].value || !normalized )
        goto make;
      switch ( right_opcode )
      {
        case 16: case 17:
          if ( !record_is(calls, count, k, INV_DRIVER_SAME_EXPRESSION, left) || calls[k].b != right_left )
            return 0;
          if ( !calls[k++].value )
            goto make;
          if ( !record_is(calls, count, k, INV_DRIVER_MAKE_UNARY, normalized) || calls[k].b != right_left || calls[k].c != right_left
               || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value) || calls[k + 1].b != *left_type )
            return 0;
          *at = k + 2, *value = calls[k + 1].value;
          return 1;
        case 81: case 82:
          if ( !shift_assignments_normalized )
            goto make;
          /* (fall through: LABEL_34) */
        case 72: case 73: case 74: case 75: case 80: case 83: case 84: case 85:
          if ( !record_is(calls, count, k, INV_DRIVER_SAME_EXPRESSION, left) || calls[k].b != right_left )
            return 0;
          if ( calls[k++].value )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_MAKE_NODE, normalized) || calls[k].b != right_left || calls[k].c != right_right || calls[k].d != right_left
                 || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value) || calls[k + 1].b != *left_type )
              return 0;
            *at = k + 2, *value = calls[k + 1].value;
            return 1;
          }
          if ( right_opcode != 72 && right_opcode != 74 && right_opcode != 83 && right_opcode != 84 && right_opcode != 85 )
            goto make;
          if ( !record_is(calls, count, k, INV_DRIVER_SAME_EXPRESSION, left) || calls[k].b != right_right )
            return 0;
          if ( !calls[k++].value )
            goto make;
          if ( !record_is(calls, count, k, INV_DRIVER_MAKE_NODE, normalized) || calls[k].b != right_right || calls[k].c != right_left || calls[k].d != right_right
               || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value) || calls[k + 1].b != *left_type )
            return 0;
          *at = k + 2, *value = calls[k + 1].value;
          return 1;
        default:
          goto make;
      }
    make:
      if ( !made_node(calls, count, k, 51, left, converted_right, left_type) )
        return 0;
      *at = k + 1, *value = calls[k].value;
      return 1;
    case 52: case 53:
      if ( !work_record(calls, count, k, INV_DRIVER_ARITH_CODE, left_type) || !bound(right_type, calls[k].b) )
        return 0;
      code = (int)(calls[k++].value & 0xff);
      if ( !code )
      {
        if ( !work_record(calls, count, k, INV_DRIVER_IS_POINTER, left_type) )
          return 0;
        if ( !calls[k++].value )
          return -1;   /* (invalid type for '+=': report_error_with_text) */
        if ( !work_record(calls, count, k, INV_DRIVER_INTEGER_TYPE_LIKE, left_type) || calls[k].b != 1 )
          return 0;
        pointer_integer = calls[k++].value;
        if ( !work_record(calls, count, k, INV_DRIVER_IS_BYTE_POINTER, left_type) )
          return 0;
        if ( calls[k++].value )
        {
          if ( right_plain && !right_word )
          {
            *at = k, *value = left;   /* (the left retyped to the right's type) */
            return 1;
          }
          if ( !record_is(calls, count, k, INV_DRIVER_NORMALIZE, right) || !made_node(calls, count, k + 1, opcode, left, right, right_type) )
            return 0;
          *at = k + 2, *value = calls[k + 1].value;
          return 1;
        }
        if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, right_type) )
          return 0;
        if ( !calls[k++].value )
          return -1;
        if ( right_plain && !right_word )
        {
          *at = k, *value = left;
          return 1;
        }
        if ( !no_pointer_scaling )
        {
          if ( !work_record(calls, count, k, INV_DRIVER_TYPE_SIZE, common_type) || !record_is(calls, count, k + 1, INV_DRIVER_TYPED_CONSTANT, calls[k].value)
               || calls[k + 1].b != pointer_integer || !record_is(calls, count, k + 2, INV_DRIVER_CONSTRUCT, 0x40d7ed) || calls[k + 2].b != right
               || calls[k + 2].c != calls[k + 1].value || !record_is(calls, count, k + 3, INV_DRIVER_CONVERT, calls[k + 2].value) || calls[k + 3].b != pointer_integer )
            return 0;
          right = calls[k + 3].value, k += 4;
        }
        if ( !made_node(calls, count, k, opcode, left, right, left_type) )
          return 0;
        *at = k + 1, *value = calls[k].value;
        return 1;
      }
      if ( !conversion(calls, count, k, right, common_type, &converted_right, &plain, &word) || (calls[k].d & 0xffff) != (unsigned int)code )
        return 0;
      ++k;
      if ( plain )   /* (a constant 0: the left itself) */
      {
        if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, common_type) )
          return 0;
        if ( calls[k++].value )
        {
          if ( !word )
          {
            *at = k, *value = left;
            return 1;
          }
        }
        else
        {
          if ( !record_is(calls, count, k, INV_DRIVER_NONZERO, converted_right + 0x1c) )
            return 0;
          if ( !calls[k++].value )
          {
            *at = k, *value = left;
            return 1;
          }
        }
      }
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, common_type) )   /* (LABEL_56) */
        return 0;
      if ( calls[k++].value )
      {
        if ( !conversion(calls, count, k, converted_right, left_type, &converted_right, &plain, &word) )
          return 0;
        ++k;
      }
      if ( !made_node(calls, count, k, opcode, left, converted_right, left_type) )
        return 0;
      *at = k + 1, *value = calls[k].value;
      return 1;
    case 56:
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, left_type) )
        return 0;
      if ( !calls[k++].value )
        return -1;
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, right_type) )
        return 0;
      if ( !calls[k++].value )
        return -1;
      /* (fall through: LABEL_78) */
    case 54: case 55:
    {
      unsigned int target;
      if ( !work_record(calls, count, k, INV_DRIVER_ARITH_CODE, left_type) || !bound(right_type, calls[k].b) )
        return 0;
      left_kind = calls[k].c & 0xff, right_kind = calls[k].d & 0xff, code = (int)(calls[k++].value & 0xff);
      if ( !code )
        return -1;
      got = 0;
      if ( opcode == 54 )
      {
        if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, common_type) )
          return 0;
        got = (int)calls[k++].value;
      }
      if ( got )
        target = *left_type;
      else if ( ((left_kind & 0x20) ^ right_kind) & 0x20 )
        target = *common_type;
      else
      {
        if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, common_type) )
          return 0;
        if ( !calls[k++].value )
          target = *common_type;
        else
        {
          if ( !work_record(calls, count, k, INV_DRIVER_TYPE_SIZE, right_type) || !work_record(calls, count, k + 1, INV_DRIVER_TYPE_SIZE, left_type) )
            return 0;
          target = (int)calls[k].value <= (int)calls[k + 1].value ? *left_type : *right_type, k += 2;
        }
      }
      if ( !record_is(calls, count, k, INV_DRIVER_CONVERT, right) || (target ? calls[k].b != target : !bound(common_type, calls[k].b)) )
        return 0;
      converted_right = calls[k].value, plain = calls[k].e >> 16 == 8 && !(calls[k].e & 8), word = calls[k].out, ++k;
      if ( !plain )
        goto make_op;
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, common_type) )
        return 0;
      if ( calls[k++].value )
      {
        if ( !word )
        {
          if ( opcode != 54 )
            return -1;   /* (cannot divide by zero) */
          goto zero;
        }
        if ( word == 1 )
        {
          if ( opcode != 56 )
          {
            *at = k, *value = left;
            return 1;
          }
          goto zero;
        }
        if ( opcode == 54 )
        {
          int simple;
          if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, left) )
            return 0;
          simple = !calls[k++].value && (left_opcode != 19 || (backend_opcode_class_flags_assignment[(signed char)((const InvNode *)left_word)->opcode_0a] & 0x10))
                   && (left_opcode == 19 || (backend_opcode_class_flags_assignment[(signed char)left_opcode] & 0x10));
          if ( simple )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_COPY_TREE, left) || !record_is(calls, count, k + 1, INV_DRIVER_CONSTRUCT, 0x40d7ed)
                 || calls[k + 1].b != calls[k].value || calls[k + 1].c != converted_right || !record_is(calls, count, k + 2, INV_DRIVER_COPY_TREE, left) )
              return 0;
            product = calls[k + 1].value, copy = calls[k + 2].value, k += 3;
            if ( (got = assigned(51, copy, product, calls, count, &k, value)) != 1 )
              return got;
            *at = k;
            return 1;
          }
          if ( left_opcode == 19 )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_POWER_OF_TWO, word) )
              return 0;
            if ( !calls[k].c && !calls[k].d )
            {
              if ( !record_is(calls, count, k + 1, INV_DRIVER_INT_CONSTANT, calls[k].out) )
                return 0;
              inner = calls[k + 1].value, k += 2;
              if ( (got = assigned(68, left, inner, calls, count, &k, value)) != 1 )
                return got;
              *at = k;
              return 1;
            }
            ++k;
          }
        }
        else if ( left_kind & 0x20 )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_POWER_OF_TWO, word) )
            return 0;
          if ( !calls[k].c && !calls[k].d )
          {
            if ( opcode == 56 ? !record_is(calls, count, k + 1, INV_DRIVER_TYPED_CONSTANT, calls[k].e - 1) || !bound(common_type, calls[k + 1].b)
                              : !record_is(calls, count, k + 1, INV_DRIVER_INT_CONSTANT, calls[k].out) )
              return 0;
            inner = calls[k + 1].value, k += 2;
            if ( (got = assigned(opcode == 56 ? 69 : 67, left, inner, calls, count, &k, value)) != 1 )
              return got;
            *at = k;
            return 1;
          }
          ++k;
        }
        goto make_op;
      }
      if ( !record_is(calls, count, k, INV_DRIVER_NONZERO, converted_right + 0x1c) )
        return 0;
      if ( calls[k++].value )
        goto make_op;
      if ( opcode != 54 )
        return -1;
    zero:
      if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, 0) )
        return 0;
      inner = calls[k++].value;
      if ( (got = assigned(51, left, inner, calls, count, &k, value)) != 1 )
        return got;
      *at = k;
      return 1;
    }
    case 67: case 68:
    case 69: case 70: case 71:
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, left_type) )
        return 0;
      if ( !calls[k++].value )
        return -1;
      if ( !work_record(calls, count, k, INV_DRIVER_IS_INTEGER, right_type) )
        return 0;
      if ( !calls[k++].value )
        return -1;
      if ( opcode == 67 || opcode == 68 )
      {
        unsigned int shift_type = (unsigned int)&shift_count_type_assignment;
        if ( !conversion(calls, count, k, right, &shift_type, &converted_right, &plain, &word) )
          return 0;
        ++k;
        if ( plain && !word )
        {
          *at = k, *value = left;
          return 1;
        }
        goto make_op;
      }
      if ( !conversion(calls, count, k, right, left_type, &converted_right, &plain, &word) )
        return 0;
      ++k;
      if ( !plain )
        goto make_op;
      if ( !word )
      {
        if ( opcode == 71 || opcode == 70 )
        {
          *at = k, *value = left;
          return 1;
        }
        if ( (got = assigned(51, left, converted_right, calls, count, &k, value)) != 1 )
          return got;
        *at = k;
        return 1;
      }
      if ( opcode == 69 )
      {
        if ( !work_record(calls, count, k, INV_DRIVER_TYPE_SIZE, left_type) || !work_record(calls, count, k + 1, INV_DRIVER_IS_BIT_FIELD, left_type) )
          return 0;
        bits = (int)calls[k].value * (calls[k + 1].value ? 1 : 8), k += 2;
        if ( bits < 0 || bits >= 34 )
          return 0;
        mask = (unsigned int)low_bit_masks_assignment[bits];
        if ( (mask & word) == mask )
        {
          *at = k, *value = left;
          return 1;
        }
      }
      goto make_op;
    default:
      return -1;   /* (ccm_template_error) */
  }
make_op:
  if ( !made_node(calls, count, k, opcode, left, converted_right, left_type) )
    return 0;
  *at = k + 1, *value = calls[k].value;
  return 1;
}

int inv_make_assignment_member(int opcode, const void *left, const void *right, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int got;
  int k = 0, result;
  if ( opt_50_dialect_assignment_node )
    return -1;
  result = assigned(opcode, (unsigned int)left, (unsigned int)right, calls, count, &k, &got);
  if ( result != 1 )
    return result;
  return k == count && got == (unsigned int)value;
}

/* the generating direction: whether a declared object's kind may stand for a read the code typed by inst's
   representative (the same type-class signature: inst prints them alike), as the parser types the read (make_indirection:
   the declaration's type).  Not between a floating type and an integer one: make_assignment converts a value between
   them (backend_convert_expression_type 00489c3c, a helper's conversion), so `*(int *) &f = 0x40000000` and `f = 2.0f`
   store the same bits but `f = 1073741824` other ones.  1 when it may.  O(1) */
static int floating_kind_ma(int kind)
{
  const InvType *t = inv_inst_kind_type(kind);
  return t && !t->derivation_count && (t->kind_qualifiers & 0x0f) >= 6 && (t->kind_qualifiers & 0x0f) <= 8;
}
int inv_make_assignment_representative(int declared, int read)
{
  return inv_inst_kind_signature(declared) == inv_inst_kind_signature(read) && !inv_make_assignment_converts(declared, read);
}
/* whether make_assignment converts a value of one kind to the other as a value (a floating type and an integer one:
   backend_convert_expression_type's helper conversion, the bits changed), not by retyping: 1.  O(1) */
int inv_make_assignment_converts(int declared, int kind)
{
  return floating_kind_ma(declared) != floating_kind_ma(kind) && !inv_rules_off("make_assignment_bits");
}

/* (a kind's arithmetic family: 1 an integer, 2 a floating type, 0 another; its size in *size.  O(1)) */
static int arithmetic_family(int kind, int *size)
{
  const InvType *ty = inv_inst_kind_type(kind);
  int code = ty && !ty->derivation_count ? ty->kind_qualifiers & 0x0f : 0;
  *size = inv_inst_kind_signature(kind) >> 8;
  return code >= 2 && code <= 5 ? 1 : code >= 6 && code <= 8 ? 2 : 0;
}

/* the generating direction: an assignment's value conversions.  make_assignment converts the value to the
   destination's type once (convert_for_assignment 0040bcb5 at its end: backend_convert_expression_type 00489c3c, one
   node), so below an arithmetic conversion a conversion of the same family to a smaller type is the source's own cast
   (`fixit.wYear = (unsigned short) atoi(p)`: MOVEQ #0,D1 / MOVE.W D0,D1 / MOVE.L D1,_fixit+0x46, the tree ASSIGN(m,
   CONVERT(CONVERT 23 (CALL)))), and so is a binary operation of a smaller integer type: the front end computes in int at
   least, and backend_convert_expression_type at 374-389 narrows a binary node by converting its operands and
   rebuilding it in the narrower type (make_binary_folded; a left shift retyped with its left operand converted), no
   conversion node left (a negation or a complement alike, 0x10 / 0x11)
   (`(short) (row + 8 + offset + 2)` pushed: CLR.W D0 / MOVE.B row,D0 / ADDQ.W #8,D0 ... EXT.L D0).  Traced:
   the original compiler trace analysis/phase12/traces/narrow-argument-v1.txt.  Of the same family: the
   generator's conversions to a floating type pass through integer kinds of its helpers' operands (the recorded example's
   long read stored into a double).  A conversion to the other family of a value of the destination's family is a cast
   too (make_assignment_round_trip_cast).  The node below `value` to mark, -1 none.  O(1) */
int inv_make_assignment_explicit(const InvTree *t, int value)
{
  const InvTreeNode *x = value >= 0 ? &t->node[value] : 0, *b;
  int below, family, size_x, size_b, size_o;
  if ( !x || x->opcode != OP_CONVERT || (x->flags & 0x100) || (below = x->left) < 0 || ((b = &t->node[below])->flags & 0x100)
       || inv_rules_off("make_assignment_cast") || !(family = arithmetic_family(x->kind, &size_x)) )
    return -1;
  if ( b->opcode == OP_CONVERT && b->left >= 0 && arithmetic_family(b->kind, &size_b) && arithmetic_family(b->kind, &size_b) != family
       && arithmetic_family(t->node[b->left].kind, &size_o) == family && !inv_rules_off("make_assignment_round_trip_cast") )
    return below;   /* (a value converted to the other family and back: convert_for_assignment's one conversion never makes the
                       inner one, `num_param[5] = (long) ((temp - I3 - I4) * 3600.0)` __dtosl then __sltod into the double
                       (the recorded example).  Traced: the original compiler trace
                       analysis/phase12/traces/round-trip-cast-v1.txt) */
  if ( arithmetic_family(b->kind, &size_b) != family || size_b >= size_x )
    return -1;
  if ( b->opcode >= 72 && b->opcode <= 85 && b->left >= 0 && b->right >= 0 && family == 1 && size_b < 4 )
    return inv_rules_off("make_assignment_narrowed_binary") ? -1 : below;   /* (a narrowed binary operation) */
  if ( (b->opcode == 16 || b->opcode == 17) && b->left >= 0 && family == 1 && size_b < 4 && !inv_rules_off("make_assignment_narrowed_unary") )
    return below;   /* (a narrowed negation or complement: backend_convert_expression_type's same case, 0x10 / 0x11, rebuilds
                       the operation in the narrower type; `*p = (unsigned char) -checksum` NEG.B then the zero extension,
                       `*p = -checksum` NEG.W; traced: the original compiler trace the recorded example) */
  return b->opcode == OP_CONVERT && b->left >= 0 && arithmetic_family(t->node[b->left].kind, &size_o) && b->kind != t->node[b->left].kind ? below : -1;
}

/* The generating direction (Phase 12 task 12; moved from the original compiler trace its debt rows): */
/* The candidates' kinds are inst's representatives, one per kind signature (inv_inst_search: inst 0044db64 prints every
   kind of a signature alike), not the compiler's own types; their front trees take the declared types where the
   parser gives them (traced: the original compiler trace analysis/phase12/traces/types-step1-exact.txt):
     a variable's read INDIRECT(VAR v) of v's signature: v's declared type (apply_pending_indirection 004405c0; a
       conversion of one size folded into the read is a preimage too, the parser's own is the declared); a global's
       read INDIRECT(SYM s + o): the member's or element's type at o (parse_postfix_expression 0043e553,
       inv_parse_operator_c_scalar_at);
     a read of a declared pointer where the parser builds a pointer (an indirection's operand, a pointer sum's
       operand: make_indirection, construct_72's pointer branch) is that pointer;
     an assignment (ASSIGN or a compound one) of a variable whole: the left side an lvalue in its declared type, the
       assignment typed so (make_assignment 0040f033); ASSIGN's right side of the assignment's signature converted in
       place (backend_convert_expression_type); p += n, p -= n of a pointer: n an integer.
   (inv_repl_auto stays exact: in the compiler's own trees the REG keeps the read's type, the round trip's test.)
   O(nodes) */
static int declared_kind_of_ma(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i], *v = x->left >= 0 ? &t->node[x->left] : 0;
  InvType scalar;
  if ( x->opcode != OP_INDIRECT || !v || !v->value || x->kind < 0 || (x->kind & (INV_KIND_SET | INV_KIND_RETYPED)) )
    return -1;
  if ( v->opcode == OP_SYMBOL && v->value2 >= 0 )
  {
    /* a global's read at an offset: the member's or element's type there (a member access, a subscript: 0043e553) */
    return inv_parse_operator_c_scalar_at((const InvType *)(v->value + 24), v->value2, inv_backend_type_size_bytes_quiet(inv_inst_kind_type(x->kind)), &scalar)
           ? inv_inst_type_kind(&scalar) : -1;
  }
  if ( v->opcode != OP_VARIABLE || (v->value & 0xff000000) == INV_TEMPORARY )
    return -1;
  return inv_inst_type_kind((const InvType *)(v->value + 24));
}

/* (a read through a pointer to a structure or union, plus a constant offset or none: the member's scalar kind there of
   the read's size (parse_postfix_expression 0043e553's `p->m`, inv_parse_operator_c_scalar_at), else -1.  O(1)) */
static int member_kind_ma(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i], *a = x->left >= 0 ? &t->node[x->left] : 0, *b = a;
  const InvType *st;
  InvType scalar;
  int offset = 0, pk;
  if ( x->opcode != OP_INDIRECT || !a || x->kind < 0 || (x->kind & (INV_KIND_SET | INV_KIND_RETYPED)) )
    return -1;
  if ( a->opcode == OP_ADD && a->left >= 0 && a->right >= 0 )
  {
    const InvTreeNode *l = &t->node[a->left], *r = &t->node[a->right];
    b = l->opcode == OP_CONST && !(l->flags & 8) ? r : r->opcode == OP_CONST && !(r->flags & 8) ? l : 0;
    offset = b == r ? l->value : b == l ? r->value : 0;
  }
  if ( !b || (pk = inv_inst_pointee_kind(b->kind)) < 0 || !(st = inv_inst_kind_type(pk)) || st->derivation_count
       || ((st->kind_qualifiers & 0x0f) != 10 && (st->kind_qualifiers & 0x0f) != 12) )
    return -1;
  return inv_parse_operator_c_scalar_at(st, offset, inv_backend_type_size_bytes_quiet(inv_inst_kind_type(x->kind)), &scalar)
         ? inv_inst_type_kind(&scalar) : -1;
}

/* (a read through a declared pointer, an element of it: the address the pointer's read itself or a sum of it and an
   index; the pointer's declared kind (a variable's, a global's or a member's, declared_kind_of_ma / member_kind_ma) its
   pointee of the read's size, construct_72 0040d422's pointer sum and make_indirection's pointee; else -1.  O(1)) */
static int element_kind_ma(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i], *a = x->left >= 0 ? &t->node[x->left] : 0;
  int sides[2], k, n = 0;
  if ( x->opcode != OP_INDIRECT || !a || x->kind < 0 || (x->kind & (INV_KIND_SET | INV_KIND_RETYPED)) )
    return -1;
  if ( a->opcode == OP_ADD && a->left >= 0 && a->right >= 0 )
    sides[n++] = a->left, sides[n++] = a->right;
  else
    sides[n++] = x->left;
  for ( k = 0; k < n; ++k )
  {
    int s = sides[k], d, pk;
    if ( t->node[s].opcode != OP_INDIRECT )
      continue;
    if ( (d = declared_kind_of_ma(t, s)) < 0 )
      d = member_kind_ma(t, s);
    if ( d >= 0 && (pk = inv_inst_pointee_kind(d)) >= 0 && inv_inst_kind_type(pk) && !inv_inst_kind_type(pk)->derivation_count
         && inv_backend_type_size_bytes_quiet(inv_inst_kind_type(pk)) == inv_backend_type_size_bytes_quiet(inv_inst_kind_type(x->kind)) )
      return pk;
  }
  return -1;
}

static int plain_kind_ma(int kind)
{
  return kind >= 0 && !(kind & (INV_KIND_SET | INV_KIND_RETYPED));
}

static int pointer_kind_ma(int kind)
{
  return plain_kind_ma(kind) && inv_inst_kind_type(kind)->derivation_count;
}

/* the read of a declared object whose declared type is a pointer of the read's size: that pointer's kind, else -1 */
static int declared_pointer_ma(const InvTree *t, int i)
{
  int d = i >= 0 ? declared_kind_of_ma(t, i) : -1;
  return d >= 0 && pointer_kind_ma(d) && !pointer_kind_ma(t->node[i].kind)
         && inv_backend_type_size_bytes_quiet(inv_inst_kind_type(d)) == inv_backend_type_size_bytes_quiet(inv_inst_kind_type(t->node[i].kind)) ? d : -1;
}

/* (a declared scalar kind with the read's volatile kept: the qualifier is the access's, a cast's (crunch's rule mode 1 on
   it, inv_gen_reads_realize), not the declaration's; synthetic-volatile-store.i, the recorded example.  O(1)) */
static int volatile_kept_ma(int declared, int read)
{
  InvType type;
  int k;
  if ( inv_rules_off("declared_volatile_kept") || !(inv_inst_kind_type(read)->kind_qualifiers & 0x80) )
    return declared;
  type = *inv_inst_kind_type(declared);
  if ( type.derivation_count || (type.kind_qualifiers & 0x80) )
    return declared;
  type.kind_qualifiers |= 0x80;
  return (k = inv_inst_type_kind(&type)) >= 0 ? k : declared;
}

/* (inst's representatives as the declarations' kinds, inv_make_assignment_representative; the pointers make_indirection
   builds.  O(nodes)) */
void inv_make_assignment_declared_representatives(InvTree *t)
{
  int i;
  for ( i = 0; i < t->count; ++i )
  {
    InvTreeNode *n = &t->node[i];
    int d = declared_kind_of_ma(t, i);
    if ( d >= 0 && plain_kind_ma(n->kind) && n->kind != d && inv_make_assignment_representative(d, n->kind) )
      n->kind = volatile_kept_ma(d, n->kind);
  }
  for ( i = 0; i < t->count; ++i )
  {
    /* where the parser builds a pointer: make_indirection's operand; one operand of a sum construct_72 typed a pointer
       (its pointer branch marks that operand converted for the address: flag 4, the pointer's class 0x0b; the other
       sum, an integer one a cast made a pointer, has no pointer operand); a read of a declared pointer of that size
       there is that pointer (inst prints it as an integer of its size alike) */
    InvTreeNode *n = &t->node[i];
    int d;
    if ( n->opcode == OP_INDIRECT && n->left >= 0 && t->node[n->left].opcode == OP_INDIRECT && (d = declared_pointer_ma(t, n->left)) >= 0 )
      t->node[n->left].kind = d;
    if ( n->opcode == OP_INDIRECT && n->left >= 0 && pointer_kind_ma(t->node[n->left].kind) && pointer_kind_ma(n->kind) )
    {
      /* make_indirection types the read as its operand's pointee: a read typed a pointer whose pointee is no pointer
         of its size is inst's pointer representative of that size, the pointee */
      InvType pointee = *inv_inst_kind_type(t->node[n->left].kind);
      int k;
      pointee.derivation_count = pointee.derivation_count - 1;
      pointee.derivation_index = pointee.derivation_index >= 0 ? pointee.derivation_index + 1 : 0;
      if ( !pointee.derivation_count && (pointee.kind_qualifiers & 0x0f) >= 1 && (pointee.kind_qualifiers & 0x0f) <= 8 )
        pointee.derivation_table = 0, pointee.derivation_index = 0;
      if ( !pointee.derivation_count && (k = inv_inst_type_kind(&pointee)) >= 0
           && inv_backend_type_size_bytes_quiet(&pointee) == inv_backend_type_size_bytes_quiet(inv_inst_kind_type(n->kind)) )
        n->kind = k;
    }
    if ( (n->opcode == OP_ADD || n->opcode == OP_SUB) && pointer_kind_ma(n->kind) && n->left >= 0 && n->right >= 0
              && !((t->node[n->left].flags | t->node[n->right].flags) & 4) && !pointer_kind_ma(t->node[n->left].kind)
              && !pointer_kind_ma(t->node[n->right].kind) )
    {
      int c = declared_pointer_ma(t, n->left) >= 0 ? n->left : n->opcode == OP_ADD && declared_pointer_ma(t, n->right) >= 0 ? n->right : -1;
      if ( c >= 0 )
        t->node[c].flags |= 4, t->node[c].converted = 0x0b;
    }
    else if ( n->opcode == OP_ADD && pointer_kind_ma(n->kind) && n->left >= 0 && n->right >= 0
              && !((t->node[n->left].flags | t->node[n->right].flags) & 4) )
    {
      /* (an array's address plus an integer: a global array (the symbol: the array decayed) or a member array (a
         sum of the symbol and constants of the sum's own pointer kind): construct_72's pointer branch converted that
         address for the sum) */
#define ARRAY_ADDRESS(x) (t->node[x].opcode == OP_SYMBOL || (t->node[x].opcode == OP_ADD && t->node[x].kind == n->kind))
      int c = ARRAY_ADDRESS(n->left) && !pointer_kind_ma(t->node[n->right].kind) ? n->left
              : ARRAY_ADDRESS(n->right) && !pointer_kind_ma(t->node[n->left].kind) ? n->right : -1;
#undef ARRAY_ADDRESS
      if ( c >= 0 && t->node[c].opcode == OP_SYMBOL && t->node[c == n->left ? n->right : n->left].opcode != OP_CONST )
      {
        /* (an index; a constant is a member's offset: below) */
        if ( t->node[c].value2 )
        {
          /* (a member array of a global: the code's operand folds the member's offset into the symbol's, `_HWD+0x108`;
             the parser's member address is the global's address converted for the sum plus that offset) */
          int at = t->node[c].value2, k, b;
          t->node[c].value2 = 0, t->node[c].flags |= 4, t->node[c].converted = 0x0b;
          if ( (k = inv_inst_tree_add(t, OP_CONST, 4, at, -1, -1)) >= 0 && (b = inv_inst_tree_add(t, OP_ADD, n->kind, 0, c, k)) >= 0 )
          {
            n = &t->node[i];   /* (the node array is the same; the index again for clarity) */
            t->node[b].flags |= 4, t->node[b].converted = 0x0b;
            if ( n->left == c )
              n->left = b;
            else
              n->right = b;
          }
        }
        else
          t->node[c].flags |= 4, t->node[c].converted = 0x0b;
      }
      else if ( c >= 0 && t->node[c].opcode == OP_ADD )
      {
        InvTreeNode *base = t->node[c].left >= 0 ? &t->node[t->node[c].left] : 0, *bytes = t->node[c].right >= 0 ? &t->node[t->node[c].right] : 0;
        t->node[c].flags |= 4, t->node[c].converted = 0x0b;
        if ( base && bytes && base->opcode == OP_SYMBOL && bytes->opcode == OP_CONST && !(bytes->flags & 8) && !(base->flags & 4) )
        {
          /* (the member's address as the parser builds it: the global's address converted for the sum (flag 4) plus
             the member's offset, parse_postfix_expression 0043e553; the code's operand folds both into one symbol
             offset, `#_HWD+0x18`) */
          bytes->value += base->value2, base->value2 = 0;
          base->flags |= 4, base->converted = 0x0b;
        }
      }
    }
  }
  for ( i = 0; i < t->count; ++i )
  {
    InvTreeNode *a = &t->node[i];
    int d, r = a->right, retyped;
    if ( !(a->opcode == OP_ASSIGN || (a->opcode >= OP_ADD_ASSIGN && a->opcode <= OP_MOD_ASSIGN) || (a->opcode >= OP_RSHIFT_ASSIGN && a->opcode <= OP_OR_ASSIGN))
         || a->left < 0 || (d = declared_kind_of_ma(t, a->left)) < 0 || !plain_kind_ma(a->kind)
         || inv_backend_type_size_bytes_quiet(inv_inst_kind_type(d)) != inv_backend_type_size_bytes_quiet(inv_inst_kind_type(a->kind)) )
      continue;
    if ( !inv_inst_kind_type(d)->derivation_count && ((inv_inst_kind_type(d)->kind_qualifiers & 0x0f) == 10 || (inv_inst_kind_type(d)->kind_qualifiers & 0x0f) == 12) )
      continue;   /* (a structure or union whole is no scalar's assignment: the left side a member, the printer's member path) */
    retyped = 0;
    if ( r >= 0 && plain_kind_ma(t->node[r].kind) )
    {
      if ( a->opcode == OP_ASSIGN && ((inv_inst_kind_signature(t->node[r].kind) == inv_inst_kind_signature(a->kind) && inv_inst_kind_signature(d)
           == inv_inst_kind_signature(a->kind)) || (t->node[r].opcode == OP_CONST && inv_make_assignment_converts(d, a->kind))) )
        t->node[r].kind = volatile_kept_ma(d, t->node[r].kind), retyped = 1;   /* (a constant stored into a floating object as an
                                                   integer's bits: the literal of those bits; a volatile read kept so) */
      else if ( a->opcode == OP_ASSIGN && inv_make_assignment_converts(d, a->kind)
                && (declared_kind_of_ma(t, r) == d || member_kind_ma(t, r) == d || element_kind_ma(t, r) == d)
                && !inv_rules_off("make_assignment_declared_source") )
      {
        /* (another kind's bits moved from an object of the destination's type: the move is the declared one's,
           `first_grav_point = Next_Recall_Grav_Rec->gravity`, inst printing a float's MOVE.L as an integer's; no cast:
           the read and its member address in the member's type, make_indirection's pointee) */
        int pk = inv_inst_pointer_kind_of(d), l = t->node[r].left;
        t->node[r].kind = d, retyped = 1, t->node[r].flags &= ~(0x100 | INV_FLAG_CAST_UNKNOWN);
        if ( pk >= 0 && l >= 0 && t->node[l].opcode == OP_ADD && pointer_kind_ma(t->node[l].kind) )
          t->node[l].kind = pk, t->node[l].flags &= ~(0x100 | INV_FLAG_CAST_UNKNOWN);
      }
      else if ( (a->opcode == OP_ADD_ASSIGN || a->opcode == OP_SUB_ASSIGN) && inv_inst_kind_type(d)->derivation_count
                && inv_inst_kind_type(t->node[r].kind)->derivation_count )
        t->node[r].kind = inv_inst_type_kind(integer_type_like(inv_inst_kind_type(t->node[r].kind), 1));
    }
    if ( !retyped && inv_make_assignment_converts(d, a->kind) && !inv_rules_off("make_assignment_bits_lvalue") )
      continue;   /* (another kind's bits stored into the object, a floating one's as an integer's or the other way, the
                     value no constant: the left side keeps the read's own kind, the source's cast lvalue `*((signed int
                     *) &f) = ...`; the declaration's type would convert the value, make_assignment 0040f033's helper
                     conversion: the recorded example's MOVE.L 0x14(A0),_first_grav_point of an integer read) */
    t->node[a->left].kind = a->kind = volatile_kept_ma(d, t->node[a->left].kind);
    t->node[a->left].flags &= ~INV_FLAG_CAST_UNKNOWN;
  }
}
