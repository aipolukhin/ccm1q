/* Inverse of ccm1q_construct_86_91 (0040dc5e, == != < > <= >=; opcodes 86 EQ, 87 NE,
   88 LT, 89 GT, 90 LE, 91 GE), from its code, for arithmetic operands:

     a = decay_operand(first); b = decay_operand(second);
     t = arithmetic_conversion_code(a, b), refined (comparison_type) for two integers:
       a or b a constant (opcode 8): one non-frame constant and the other not: 00487ead
         narrows t to the narrowest kind, from the other operand's kind up and narrower
         than t, that holds the constant (narrow_for_constant); otherwise t is kept;
       else signedness differing: unsigned char against signed char / short compares
         as short (DAT_004bdb84 < DAT_004bdb86);
       else the wider of the two kinds (the second on equal widths);
     == / !=: a non-frame constant first is swapped to the right; then a non-frame
       constant 0 on the right, or 1 against a one-byte bit field (00485acf), gives
       make_logical_not of the left (twice for != 0 and == 1);
     a = convert(a, t), b = convert(b, t);
     t unsigned with GT and a the constant 0, or LT and b the constant 0: the comma
       (construct_49_50) of the other operand and 0;
     two non-frame constants: folded to a constant;
     else make_node(op, a, b, int).

   inv_ccm1q_construct_86_91 inverts the make_node result: the children are of kind t; each
   child's sources are those of its conversion to t (inv_backend_convert_expression_type_arithmetic), for a
   non-frame constant child the same value in every integer kind that holds it (00487ead
   narrows a constant only to a kind it fits, which keeps its value); the pairs whose
   comparison_type is t and that no earlier branch takes, and for == / != the pairs a
   constant first was swapped from.  The pointer operands (convert_for_address, then the
   arithmetic branch) and the comma results are not inverted yet.  For == and != the
   make_logical_not results are inverted too (logical_not_pairs: the operand through
   inv_make_logical_not, once or twice, with the 0 or 1 constants of every arithmetic
   kind, in either order). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
extern int __cdecl integer_kind_code(const InvType *type) __asm__("FUN_00486ebb");
extern int __cdecl fits_signed(int value, int bits) __asm__("FUN_0048f5e1");
extern int __cdecl fits_unsigned(int value, int bits) __asm__("FUN_0048f5b0");
extern int __cdecl is_bit_field_type(const InvType *type) __asm__("FUN_00485acf");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");
extern int __cdecl nonzero(const int *value) __asm__("FUN_0048f850");
extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");
extern unsigned int __cdecl fold_to_width(unsigned int value, int bits, int signed_requested) __asm__("FUN_0048f6e1");
extern short ccm_type_widths[] __asm__("DAT_004bdb80");
extern InvType comparison_result_type __asm__("DAT_004b4b68");   /* int */

/* 00487ead without its warnings: the kind t becomes for the constant c (c_signed: of a
   signed kind) compared with an operand of kind `other` */
static int narrow_for_constant(int t, int c, int c_signed, int other)
{
  int width = ccm_type_widths[t & 0xf], other_width = ccm_type_widths[other & 0xf];
  int negative_unsigned = 0, negative_signed = 0, k = other & 0xf;
  if ( c < 0 )
  {
    if ( c_signed )
      negative_signed = 1;
    else
      negative_unsigned = 1;
  }
  while ( k )
  {
    int w = ccm_type_widths[k];
    if ( w >= width )
      break;
    if ( !negative_unsigned && fits_signed(c, 8 * w) && (!(other & 0x20) || w > other_width) )
      return k;
    if ( !negative_signed && fits_unsigned(c, 8 * w) && (other & 0x20) )
      return k | 0x20;
    k = k == 2 ? 3 : k == 3 ? 4 : 0;
  }
  return t;
}

static int plain_constant(const InvTreeNode *n)
{
  return n->opcode == OP_CONST && !(n->flags & 8);
}

/* the kind construct_86_91 converts the decayed operands a and b to (0: not both
   arithmetic) */
static int comparison_type(const InvTree *a, const InvTree *b)
{
  const InvTreeNode *x = &a->node[a->root], *y = &b->node[b->root];
  const InvType *ta = inv_inst_kind_type(x->kind);
  InvType first = *ta, second;
  int t, ka, kb;
  second = *inv_inst_kind_type(y->kind);
  t = arithmetic_conversion_code(&first, &second);
  if ( !t || !(ka = integer_kind_code(&first)) || !(kb = integer_kind_code(&second)) )
    return t;
  if ( x->opcode == OP_CONST || y->opcode == OP_CONST )
  {
    if ( plain_constant(x) && !plain_constant(y) )
      t = narrow_for_constant(t, x->value, !(ka & 0x20), kb);
    else if ( !plain_constant(x) && plain_constant(y) )
      t = narrow_for_constant(t, y->value, !(kb & 0x20), ka);
  }
  else if ( (ka ^ kb) & 0x20 )
  {
    if ( ccm_type_widths[2] < ccm_type_widths[3] && (ka == 0x22 || kb == 0x22) && (ka == 2 || ka == 3 || kb == 2 || kb == 3) )
      t = 3;
  }
  else
    t = ccm_type_widths[ka & 0xf] <= ccm_type_widths[kb & 0xf] ? kb : ka;
  return t;
}

/* whether == / != with the operands a (left after the swap) and b takes the
   make_logical_not branch */
static int logical_not_branch(const InvTree *a, const InvTree *b)
{
  const InvTreeNode *y = &b->node[b->root];
  const InvType *ta = inv_inst_kind_type(a->node[a->root].kind);
  if ( !plain_constant(y) )
    return 0;
  if ( is_bit_field_type(ta) && y->value == 1 && backend_type_size_bytes(ta) == 1 )
    return 1;
  if ( !ccm_header_is_integer(inv_inst_kind_type(y->kind)) )
  {
    int words[2];
    words[0] = y->value, words[1] = y->value2;
    return !nonzero(words);
  }
  return !y->value;
}

/* the sources of a child's conversion to t: a non-frame constant keeps its value in every
   integer kind that holds it */
static int child_sources(const InvTree *c, int t, InvTree *out, int max)
{
  const InvTreeNode *n = &c->node[c->root];
  int count = 0, b, u, q, f;
  if ( !plain_constant(n) || (inv_inst_kind_type(t)->kind_qualifiers & 0xf) < 2 || (inv_inst_kind_type(t)->kind_qualifiers & 0xf) > 5 )
    return inv_backend_convert_expression_type_arithmetic(c, c->root, t, out, max);
  for ( b = 2; b <= 5; ++b )
    for ( u = 0; u < 2; ++u )
      for ( q = 0; q < 4; ++q )
        for ( f = 0; f < 2 && count < max; ++f )
      {
        int kind = b | (u ? 0x20 : 0) | (q << 6) | (f ? 0x10 : 0);   /* the integer kinds of arithmetic_kinds (00489c3c's inverse) */
        if ( (int)fold_to_width((unsigned int)n->value, 8 * ccm_type_widths[b], !u) != n->value )
          continue;
        out[count] = *c;
        out[count].node[out[count].root].kind = kind;
        ++count;
      }
  return count;
}

/* the constants of the make_logical_not branch: value (0 or 1) in every arithmetic kind
   (zero also as a floating -0, which nonzero 0048f850 does not count) */
static int branch_constants(int value, InvTree *out, int max)
{
  int count = 0, b, u, q, f, sign;
  for ( b = 2; b <= 8; ++b )
    for ( u = 0; u < (b <= 5 ? 2 : 1); ++u )
      for ( q = 0; q < 4; ++q )
        for ( f = 0; f < 2; ++f )
          for ( sign = 0; sign < (b >= 6 && !value ? 2 : 1) && count < max; ++sign )
          {
            InvTree *c = &out[count];
            if ( b >= 6 && value )
              continue;    /* 1 only against a one-byte bit field: an integer constant */
            c->count = 0;
            c->root = inv_inst_tree_add(c, OP_CONST, b | (u ? 0x20 : 0) | (q << 6) | (f ? 0x10 : 0), sign ? (int)0x80000000u : value, -1, -1);
            c->node[c->root].value2 = 0;
            ++count;
          }
  return count;
}

/* == / != taking the make_logical_not branch: t = !a (== 0, != 1) or !!a (!= 0, == 1),
   the constant (0, or 1 against a one-byte bit field a) second or swapped from first */
static int logical_not_pairs(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree once[32], twice[64], *constants;
  if ( !constants )
    constants = inv_chain_trees(256);
  int n1, n2 = 0, k, value, count = 0;
  n1 = inv_make_logical_not(t, once, 32);
  for ( k = 0; k < n1; ++k )
    n2 += inv_make_logical_not(&once[k], twice + n2, 64 - n2);
  for ( value = 0; value <= 1; ++value )
  {
    /* !a for == 0 and != 1, !!a for != 0 and == 1 */
    int single = (op == OP_EQ) == (value == 0), m = single ? n1 : n2, nc = branch_constants(value, constants, 256), i, j;
    InvTree *as = single ? once : twice;
    for ( i = 0; i < m; ++i )
    {
      const InvType *ta = inv_inst_kind_type(as[i].node[as[i].root].kind);
      if ( value == 1 && !(is_bit_field_type(ta) && backend_type_size_bytes(ta) == 1) )
        continue;
      for ( j = 0; j < nc && count + 2 <= max; ++j )
      {
        InvType first = *ta, second = *inv_inst_kind_type(constants[j].node[constants[j].root].kind);
        if ( !arithmetic_conversion_code(&first, &second) || !logical_not_branch(&as[i], &constants[j]) )
          continue;
        firsts[count] = as[i], seconds[count] = constants[j], ++count;
        firsts[count] = constants[j], seconds[count] = as[i], ++count;
      }
    }
  }
  return count;
}

int inv_ccm1q_construct_86_91(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree *xs, *ys;
  if ( !xs )
    xs = inv_chain_trees(256), ys = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  int kind, nx, ny, i, j, count = 0, unsigned_kind;
  InvTree x, y;
  if ( (op == OP_EQ || op == OP_NE) && (n->opcode == OP_LNOT || n->opcode == 49) )
    return logical_not_pairs(op, t, firsts, seconds, max);
  if ( n->opcode != op || op < OP_EQ || op > OP_GE || n->left < 0 || n->right < 0 || n->kind != inv_inst_type_kind(&comparison_result_type) )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &x);
  inv_make_binary_folded_subtree(t, n->right, &y);
  kind = x.node[x.root].kind;
  if ( y.node[y.root].kind != kind || inv_inst_kind_type(kind)->derivation_count )
    return 0;
  if ( plain_constant(&x.node[x.root]) && plain_constant(&y.node[y.root]) )
    return 0;              /* two constants are folded */
  unsigned_kind = inv_inst_kind_type(kind)->kind_qualifiers & 0x20;
  if ( unsigned_kind && ((op == OP_GT && plain_constant(&x.node[x.root]) && !x.node[x.root].value)
                         || (op == OP_LT && plain_constant(&y.node[y.root]) && !y.node[y.root].value)) )
    return 0;              /* the comma branch */
  nx = child_sources(&x, kind, xs, 256);
  ny = child_sources(&y, kind, ys, 256);
  for ( i = 0; i < nx; ++i )
    for ( j = 0; j < ny && count < max; ++j )
    {
      if ( op != OP_EQ && op != OP_NE )
      {
        if ( comparison_type(&xs[i], &ys[j]) == kind )
          firsts[count] = xs[i], seconds[count] = ys[j], ++count;
        continue;
      }
      if ( logical_not_branch(&xs[i], &ys[j]) )
        continue;
      /* the operands as given (a constant first would have been swapped), or swapped:
         the constant was first */
      if ( !plain_constant(&xs[i].node[xs[i].root]) && comparison_type(&xs[i], &ys[j]) == kind )
        firsts[count] = xs[i], seconds[count] = ys[j], ++count;
      if ( plain_constant(&ys[j].node[ys[j].root]) && comparison_type(&ys[j], &xs[i]) == kind && count < max )
        firsts[count] = ys[j], seconds[count] = xs[i], ++count;
    }
  return count;
}

/* The driver's inverse (batch 127), from its code: both operands decayed (decay_operand),
   their types copied; with an arithmetic conversion code (arithmetic_conversion_code of the
   copies) the common kind is narrowed for a constant compared with a variable
   (integer_kind_code of each, narrow_comparison_type) or chosen by the kinds' signs and
   widths; == / != (86 / 87) with a constant left side swap the sides, then a one-bit field
   compared with 1 (header_is_bit_field, backend_type_size_bytes) or anything compared with
   0 (ccm_header_is_integer, else nonzero) is a logical not (make_logical_not, twice for the
   one that keeps the truth).  The rest convert both sides to the common kind
   (backend_convert_expression_type): an unsigned comparison with 0 that is always decided
   is the "variable being compared to ..." warning (report_format_0x12) and the comma of the
   two (ccm1q_construct_49_50 with 49, the sides swapped for 89); variables give the node
   (make_node, int type); two constants are folded (the integer words, or ccm_compare_fp
   against 0) into the left one, typed int.  Without a code (C: opt_50 off) a pointer side
   is converted for address to the integer like its type (integer_type_like,
   convert_for_address), an integer side other than 0 is the "comparing pointer to integer"
   message (report_message_0x12), another the "invalid types for compare" message (a trap
   stub: -1), unassignable pointers the "comparing different pointer types" message, and the
   comparison repeats by the function's own call (inline).  So the trace, parsed once (the
   decays' records with the decayed nodes' opcode, flags and word, the code's with both
   kinds' words, the conversions' with their results'), and the folded node after give the
   operands (inv_ccm1q_construct_86_91_member: 1, or 0). */
extern short char_type_width_86 __asm__("DAT_004bdb84");
extern short short_type_width_86 __asm__("DAT_004bdb86");
extern short ccm_type_widths_86 __asm__("DAT_004bdb80");
extern unsigned int int_type_header_86[2] __asm__("DAT_004b4b68");
extern char opt_50_dialect_86 __asm__("DAT_004be690");
extern char str_variable_being_compared_86[] __asm__("s_%s_variable_being_compared_to_ou_004b4ae0");
extern char str_unsigned_86[] __asm__("s_unsigned_004a1d08");
extern char str_comparing_pointer_to_integer_86[] __asm__("s_comparing_pointer_to_integer_004a1c70");
extern char str_comparing_different_pointer_type_86[] __asm__("s_comparing_different_pointer_type_004a1d14");

static int unflagged_86(unsigned int opcode_flags)
{
  return opcode_flags >> 16 == 8 && !(opcode_flags & 8);
}

static int folded_86(int opcode, int unsigned_kind, unsigned int left_value, unsigned int right_value)
{
  if ( opcode == 86 || opcode == 87 )
    return (right_value == left_value) != (opcode == 87);
  if ( unsigned_kind )
    return opcode == 88 ? right_value > left_value : opcode == 89 ? right_value < left_value : opcode == 90 ? right_value >= left_value
                                                                                                           : opcode == 91 && right_value <= left_value;
  return opcode == 88 ? (int)right_value > (int)left_value : opcode == 89 ? (int)right_value < (int)left_value
                                                                          : opcode == 90 ? (int)right_value >= (int)left_value : opcode == 91 && (int)right_value <= (int)left_value;
}

/* the logical not of a side, twice when the comparison keeps its truth */
static int nots_86(unsigned int side, int twice, const InvDriverCall *c, int n, int *k, unsigned int *value)
{
  if ( *k >= n || c[*k].kind != INV_DRIVER_LOGICAL_NOT || c[*k].a != side )
    return 0;
  *value = c[(*k)++].value;
  if ( twice )
  {
    if ( *k >= n || c[*k].kind != INV_DRIVER_LOGICAL_NOT || c[*k].a != *value )
      return 0;
    *value = c[(*k)++].value;
  }
  return 1;
}

static int compared_in_order_86(int opcode, unsigned int first, unsigned int second, const InvDriverCall *calls, int count, int *at, unsigned int *value)
{
  const short *widths = &ccm_type_widths_86;
  const InvDriverCall *c = calls + *at;
  unsigned int left, right, left_state, right_state, left_word, right_word, code, left_type, right_type;
  int n = count - *at, k;
  if ( n < 3 || c[0].kind != INV_DRIVER_DECAY || c[0].a != first || c[1].kind != INV_DRIVER_DECAY || c[1].a != second || c[2].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  left = c[0].value, left_state = c[0].c, left_word = c[0].d, right = c[1].value, right_state = c[1].c, right_word = c[1].d;
  code = c[2].value & 0xff, left_type = c[2].c, right_type = c[2].d, k = 3;
  if ( code )
  {
    unsigned int common = code, left_kind, right_kind, lo, ro, lo_state, ro_state, ro_word, converted_left, converted_right;
    const InvDriverCall *lc, *rc;
    if ( k >= n || c[k].kind != INV_DRIVER_INTEGER_KIND )
      return 0;
    left_kind = c[k++].value & 0xff;
    if ( left_kind )
    {
      if ( k >= n || c[k].kind != INV_DRIVER_INTEGER_KIND )
        return 0;
      right_kind = c[k++].value & 0xff;
      if ( right_kind )
      {
        if ( left_state >> 16 == 8 || right_state >> 16 == 8 )
        {
          int narrowed = 0;
          unsigned int constant = 0, constant_kind = 0, other_kind = 0;
          if ( !unflagged_86(left_state) || unflagged_86(right_state) )
          {
            if ( !unflagged_86(left_state) && unflagged_86(right_state) )
              narrowed = 1, constant = right_word, constant_kind = right_kind, other_kind = left_kind;
          }
          else
            narrowed = 1, constant = left_word, constant_kind = left_kind, other_kind = right_kind;
          if ( narrowed )
          {
            if ( k >= n || c[k].kind != INV_DRIVER_NARROW_COMPARE || c[k].b != constant || (int)c[k].c != !(constant_kind & 0x20)
                 || (c[k].d & 0xff) != other_kind )
              return 0;
            common = c[k++].out;
          }
        }
        else if ( ((right_kind & 0x20) ^ left_kind) & 0x20 )
        {
          if ( char_type_width_86 < short_type_width_86 && (left_kind == 34 || right_kind == 34)
               && (left_kind == 2 || left_kind == 3 || right_kind == 2 || right_kind == 3) )
            common = 3;
        }
        else
          common = widths[left_kind & 15] <= widths[right_kind & 15] ? right_kind : left_kind;
      }
    }
    common &= 0xff;
    lo = left, ro = right, lo_state = left_state, ro_state = right_state, ro_word = right_word;
    if ( opcode == 86 || opcode == 87 )
    {
      if ( unflagged_86(left_state) )
        lo = right, ro = left, lo_state = right_state, ro_state = left_state, ro_word = left_word;
      if ( unflagged_86(ro_state) )
      {
        unsigned int zero;
        if ( k >= n || c[k].kind != INV_DRIVER_IS_BIT_FIELD || c[k].a != lo )
          return 0;
        if ( c[k++].value && ro_word == 1 )
        {
          if ( k >= n || c[k].kind != INV_DRIVER_TYPE_SIZE || c[k].a != lo )
            return 0;
          if ( c[k++].value == 1 )
          {
            if ( !nots_86(lo, opcode == 86, c, n, &k, value) )
              return 0;
            *at += k;
            return 1;
          }
        }
        if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER || c[k].a != ro )
          return 0;
        if ( c[k++].value )
          zero = !ro_word;
        else
        {
          if ( k >= n || c[k].kind != INV_DRIVER_NONZERO || c[k].a != ro + 28 )
            return 0;
          zero = !c[k++].value;
        }
        if ( zero )
        {
          if ( !nots_86(lo, opcode == 87, c, n, &k, value) )
            return 0;
          *at += k;
          return 1;
        }
      }
    }
    if ( k + 1 >= n || c[k].kind != INV_DRIVER_CONVERT || c[k].a != lo || (c[k].d & 0xffff) != common || c[k + 1].kind != INV_DRIVER_CONVERT || c[k + 1].a != ro
         || c[k + 1].b != c[k].b )
      return 0;
    lc = &c[k], rc = &c[k + 1], k += 2, converted_left = lc->value, converted_right = rc->value;
    if ( (common & 0x20) && ((opcode == 89 && unflagged_86(lc->e) && !lc->out) || (opcode == 88 && unflagged_86(rc->e) && !rc->out)) )
    {
      unsigned int a = converted_left, b = converted_right;
      if ( k + 1 >= n || c[k].kind != INV_DRIVER_FORMAT12 || c[k].a != (unsigned int)str_variable_being_compared_86 || c[k].b != (unsigned int)str_unsigned_86 )
        return 0;
      if ( opcode == 89 )
        a = converted_right, b = converted_left;
      if ( c[k + 1].kind != INV_DRIVER_CONSTRUCT || c[k + 1].a != 0x40d010 || c[k + 1].b != 49 || c[k + 1].c != a || c[k + 1].d != b )
        return 0;
      *value = c[k + 1].value, *at += k + 2;
      return 1;
    }
    if ( !unflagged_86(lc->e) || !unflagged_86(rc->e) )
    {
      if ( k >= n || c[k].kind != INV_DRIVER_MAKE_NODE || (int)(signed char)c[k].a != opcode || c[k].b != converted_left || c[k].c != converted_right
           || c[k].d != (unsigned int)int_type_header_86 )
        return 0;
      *value = c[k].value, *at += k + 1;
      return 1;
    }
    {
      unsigned int left_value, right_value;
      const unsigned int *node = (const unsigned int *)converted_left;
      if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER || c[k].a != lc->b )
        return 0;
      if ( c[k++].value )
        left_value = lc->out, right_value = rc->out;
      else
      {
        if ( k >= n || c[k].kind != INV_DRIVER_FP_COMPARE || c[k].a != converted_left + 28 || c[k].b != converted_right + 28 )
          return 0;
        left_value = c[k++].value, right_value = 0;
      }
      if ( node[7] != (unsigned int)folded_86(opcode, (common & 0x20) != 0, left_value, right_value) || node[0] != int_type_header_86[0] || node[1] != int_type_header_86[1] )
        return 0;
      *value = converted_left, *at += k;
      return 1;
    }
  }
  /* no code: pointer or integer sides, then the comparison again */
  {
    unsigned int common_kind = 0, left_side = left, right_side = right, side_state = left_state, side_word = left_word;
    if ( opt_50_dialect_86 )
      return -1;
    if ( k >= n || c[k].kind != INV_DRIVER_IS_POINTER )
      return 0;
    if ( c[k++].value )
    {
      if ( k + 1 >= n || c[k].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[k].b || c[k + 1].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || c[k + 1].a != left
           || c[k + 1].b != c[k].value )
        return 0;
      common_kind = left_type & 0xff, left_side = c[k + 1].value, side_state = c[k + 1].e, side_word = c[k + 1].out, k += 2;
    }
    else
    {
      if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER )
        return 0;
      if ( !c[k++].value )
        return -1;
      if ( !(unflagged_86(left_state) && !left_word) )
      {
        if ( k >= n || c[k].kind != INV_DRIVER_MESSAGE12 || c[k].a != (unsigned int)str_comparing_pointer_to_integer_86 )
          return 0;
        ++k;
      }
    }
    if ( k >= n || c[k].kind != INV_DRIVER_IS_POINTER )
      return 0;
    if ( c[k++].value )
    {
      unsigned int address_type;
      if ( k >= n || c[k].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[k].b )
        return 0;
      address_type = c[k++].value;
      if ( common_kind )
      {
        if ( k >= n || c[k].kind != INV_DRIVER_TYPES_ASSIGNABLE || c[k].c != 4 )
          return 0;
        if ( !c[k++].value
             && ((opcode != 86 && opcode != 87)
                 || ((left_type >> 8 & 0xff) != 1 || (left_type & 0xf) != 1 || !unflagged_86(side_state) || side_word)
                        && ((right_type >> 8 & 0xff) != 1 || (right_type & 0xf) != 1 || !unflagged_86(right_state) || right_word)) )
        {
          if ( k >= n || c[k].kind != INV_DRIVER_MESSAGE12 || c[k].a != (unsigned int)str_comparing_different_pointer_type_86 )
            return 0;
          ++k;
        }
      }
      if ( k >= n || c[k].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || c[k].a != right || c[k].b != address_type )
        return 0;
      right_side = c[k++].value;
    }
    else
    {
      if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER )
        return 0;
      if ( !c[k++].value )
        return -1;
      if ( !(unflagged_86(right_state) && !right_word) )
      {
        if ( k >= n || c[k].kind != INV_DRIVER_MESSAGE12 || c[k].a != (unsigned int)str_comparing_pointer_to_integer_86 )
          return 0;
        ++k;
      }
    }
    *at += k;
    return compared_in_order_86(opcode, left_side, right_side, calls, count, at, value);
  }
}

int inv_ccm1q_construct_86_91_member(int opcode, const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int got;
  int at = 0, r = compared_in_order_86(opcode, (unsigned int)left_operand, (unsigned int)right_operand, calls, count, &at, &got);
  return r < 0 ? -1 : r == 1 && at == count && got == (unsigned int)value;
}
