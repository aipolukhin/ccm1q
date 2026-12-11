/* Inverse of ccm1q_construct_74 (0040d7ed, the * operator) for a constant factor, the
   way construct_72 scales a pointer's integer: construct_74(n, constant c), from its code:

     both constants: folded by 0040c91a: one constant n * c;
     an integer constant factor: multiply_by_constant (004105ea): |c| == 1: n (or -n);
       otherwise, within the cost options (opt_10/opt_12), a chain of shifts and additions
       over copies of n (v = n; v = (v << k) + n ...; a final shift; NEG for c < 0);
       else (and for the other paths) 0040c8a4(74, n, c): MUL with the constant first.

   inv_ccm1q_construct_74_scale_by_constant returns the operands n with construct_74(n, c) == t: the chain's
   one leaf when the chain's coefficient is c, a MUL's other operand, a folded constant
   divided by c; each through the sources of its arithmetic conversion. A chain over a
   temporary (an operand with side effects) is not inverted. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_backend_convert_expression_type_arithmetic(const InvTree *b, int root, int target, InvTree *out, int max);

/* the coefficient of t's subtree i as a chain of shifts, additions and negations over
   the leaf `leaf` (0 if it is not such a chain) */
static int chain_coefficient(const InvTree *t, int i, const InvTree *leaf, int *ok)
{
  const InvTreeNode *n = &t->node[i];
  if ( inv_inst_tree_equal(t, i, leaf, leaf->root) )
    return 1;
  if ( n->opcode == OP_LSHIFT && n->right >= 0 && t->node[n->right].opcode == OP_CONST )
    return chain_coefficient(t, n->left, leaf, ok) << t->node[n->right].value;
  if ( n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 )
    return chain_coefficient(t, n->left, leaf, ok) + chain_coefficient(t, n->right, leaf, ok);
  if ( n->opcode == OP_NEG && n->left >= 0 )
    return -chain_coefficient(t, n->left, leaf, ok);
  *ok = 0;
  return 0;
}

static int add_operands(const InvTree *x, int target, InvTree *out, int count, int max)
{
  static InvTree sources[128];
  int m = inv_backend_convert_expression_type_arithmetic(x, x->root, target, sources, 128), k, j;
  for ( k = 0; k < m && count < max; ++k )
  {
    for ( j = 0; j < count && !inv_inst_tree_equal(&out[j], out[j].root, &sources[k], sources[k].root); ++j )
      ;
    if ( j == count )
      out[count++] = sources[k];
  }
  return count;
}

int inv_ccm1q_construct_74_scale_by_constant(const InvTree *t, int c, InvTree *out, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  int count = 0;
  InvTree x;
  if ( c == 0 )
    return 0;
  if ( n->opcode == OP_CONST && !(n->flags & 8) )
  {
    /* folded: the operand a constant c divides */
    if ( n->value % c == 0 )
    {
      x.count = 0;
      x.root = inv_inst_tree_add_like(&x, n, -1, -1);
      x.node[x.root].value = n->value / c;
      count = add_operands(&x, n->kind, out, count, max);
    }
    return count;
  }
  if ( c == 1 || c == -1 )
  {
    if ( c == 1 )
      return add_operands(t, n->kind, out, count, max);
    if ( n->opcode == OP_NEG && n->left >= 0 )
    {
      inv_make_binary_folded_subtree(t, n->left, &x);
      return add_operands(&x, n->kind, out, count, max);
    }
    return 0;
  }
  if ( n->opcode == OP_MUL && n->left >= 0 && n->right >= 0 )
  {
    /* 0040c8a4(74, n, c): the constant first (0040c91a's order) */
    int k = t->node[n->left].opcode == OP_CONST ? n->left : n->right, o = k == n->left ? n->right : n->left;
    if ( t->node[k].opcode == OP_CONST && !(t->node[k].flags & 8) && t->node[k].value == c )
    {
      inv_make_binary_folded_subtree(t, o, &x);
      count = add_operands(&x, n->kind, out, count, max);
    }
    return count;
  }
  {
    /* a chain: its one leaf is the innermost left operand */
    int i = t->root, ok = 1;
    while ( t->node[i].opcode == OP_LSHIFT || t->node[i].opcode == OP_ADD || t->node[i].opcode == OP_NEG )
    {
      if ( t->node[i].left < 0 )
        return 0;
      i = t->node[i].left;
    }
    if ( i == t->root )
      return 0;
    inv_make_binary_folded_subtree(t, i, &x);
    if ( chain_coefficient(t, t->root, &x, &ok) == c && ok )
      count = add_operands(&x, x.node[x.root].kind, out, count, max);
  }
  return count;
}

/* Inverse of ccm1q_construct_74 itself (the * operator), from its code:

     a, b decayed; D = arithmetic_conversion_code(a, b);
     an integer D and exactly one non-frame constant operand: multiply_by_constant
       (004105ea) of the converted constant and operand; its tree is the result (|c| 1:
       the operand or its negation; a cheap c: a chain of << and +);
     the 16 / 8-bit multiply (DAT_004b3cc8 and DAT_004b3d48 rules present, D of 2 or 4
       bytes, both operands holding a value of half the width: mul_words_taken):
       make_node(MUL_WORDS 77 / MUL_BYTES 76, convert(a, half), convert(b, half), D);
     else make_binary_converted(MUL 74, a, b).

   inv_ccm1q_construct_74 returns the operand pairs: for a MUL node, the sources of its
   children's conversions to D (inv_ccm1q_construct_72_arithmetic_pairs) for which neither earlier branch is
   taken (multiply_by_constant in a child process: it must give nothing for a constant
   child; mul_words_taken replicated); for a chain, the leaf on its left spine whose
   chain coefficient c makes multiply_by_constant(c, leaf) this very tree (checked in a
   child), with the constant c, in either order; any result r with the constant 1.  The
   MUL_WORDS / MUL_BYTES nodes are not inverted yet. */
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
extern InvNode *__cdecl multiply_by_constant(InvNode *constant, InvNode *operand) __asm__("FUN_004105ea");
extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
extern void *mul_bytes_rules __asm__("PTR_DAT_004b3cc8");   /* backend_parent_rules_by_opcode[76] MUL_BYTES (004681a0) */
extern void *mul_words_rules __asm__("PTR_DAT_004b3d48");   /* [77] MUL_WORDS */
extern int half_width_kinds[5] __asm__("DAT_004a1ca8");
extern int __cdecl fits_kind(int value, int bits, int signed_requested) __asm__("FUN_0048f683");
extern int __cdecl integer_kind_code(const InvType *type) __asm__("FUN_00486ebb");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");
extern short ccm_type_widths[] __asm__("DAT_004bdb80");

static int plain(const InvTreeNode *n)
{
  return n->opcode == OP_CONST && !(n->flags & 8);
}

/* multiply_by_constant(the constant c of kind d, x) in a child: whether it gives a tree
   (expect 0) or exactly the tree expect */
static int multiply_result(const InvTree *x, int d, int c, const InvTree *expect)
{
  int pid = (++inv_inst_fork_counts[INV_FORK_MULTIPLY], fork()), status = -1;
  if ( pid == 0 )
  {
    InvTree both;
    int l, r;
    InvNode *root, *result;
    inv_inst_child_begin();
    both.count = 0;
    l = inv_inst_tree_add(&both, OP_CONST, d, c, -1, -1);
    r = inv_make_binary_folded_tree_copy_into(&both, x, x->root);
    both.root = l >= 0 && r >= 0 ? inv_inst_tree_add(&both, 49, d, 0, l, r) : -1;
    if ( both.root < 0 )
      _exit(1);
    root = inv_inst_tree_build(&both, both.root);
    result = multiply_by_constant((InvNode *)root->left_1c, (InvNode *)root->right_20);
    _exit(result && (!expect || inv_inst_node_matches_tree(result, expect, expect->root)) ? 0 : 1);
  }
  if ( pid < 0 || waitpid(pid, &status, 0) != pid )
    return 0;
  return status == 0;
}

/* construct_74's test for the 16 / 8-bit multiply on the decayed operands a, b */
static int mul_words_taken(const InvTree *a, const InvTree *b, int d)
{
  const InvTreeNode *x = &a->node[a->root], *y = &b->node[b->root];
  const InvType *dt = inv_inst_kind_type(d);
  int width, half, ka, kb, wa, wb, sign, i;
  if ( !mul_words_rules || !mul_bytes_rules || (x->opcode == OP_CONST && y->opcode == OP_CONST) || !ccm_header_is_integer(dt) )
    return 0;
  width = ccm_type_widths[dt->kind_qualifiers & 0xf];
  if ( width != 2 && width != 4 )
    return 0;
  half = width >> 1;
  ka = integer_kind_code(inv_inst_kind_type(x->kind));
  kb = integer_kind_code(inv_inst_kind_type(y->kind));
  wa = ccm_type_widths[ka & 0xf];
  wb = ccm_type_widths[kb & 0xf];
  if ( ((ka ^ kb) & 0x20) && !plain(y) && !plain(x) )
    return 0;
  sign = !plain(x) ? ka & 0x20 : kb & 0x20;
  if ( half < wa && (!plain(x) || !fits_kind(x->value, 8 * half, sign == 0)) )
    return 0;
  if ( wb > half && (!plain(y) || !fits_kind(y->value, 8 * half, sign == 0)) )
    return 0;
  for ( i = 0; half_width_kinds[i] && ccm_type_widths[half_width_kinds[i]] != half; ++i )
    ;
  return half_width_kinds[i] != 0;
}

static int no_mul_words(const InvTree *a, const InvTree *b, const void *context)
{
  return !mul_words_taken(a, b, *(const int *)context);
}

static int add_pairs(const InvTree *as, int na, const InvTree *bs, int nb, int d, InvTree *firsts, InvTree *seconds, int count, int max)
{
  int i, j;
  for ( i = 0; i < na; ++i )
    for ( j = 0; j < nb && count < max; ++j )
      if ( arithmetic_conversion_code(inv_inst_kind_type(as[i].node[as[i].root].kind), inv_inst_kind_type(bs[j].node[bs[j].root].kind))
           == (inv_inst_kind_type(d)->kind_qualifiers & 0x2f) )
      {
        firsts[count] = as[i], seconds[count] = bs[j], ++count;
        if ( count < max )
          firsts[count] = bs[j], seconds[count] = as[i], ++count;   /* the constant first */
      }
  return count;
}

int inv_ccm1q_construct_74(const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[4], rights[4], *as, *cs;
  if ( !as )
    as = inv_chain_trees(256), cs = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  int d = n->kind, count = 0, na, nc, i;
  InvTree one;
  if ( inv_inst_kind_type(d)->derivation_count || !arithmetic_conversion_code(inv_inst_kind_type(d), inv_inst_kind_type(d)) )
    return 0;
  if ( n->opcode == OP_MUL && n->left >= 0 && n->right >= 0 )
  {
    int splits = inv_make_binary_folded(OP_MUL, t, lefts, rights, 4), constant = -1;
    if ( plain(&t->node[n->left]) && plain(&t->node[n->right]) )
      splits = 0;          /* folded */
    else if ( plain(&t->node[n->left]) )
      constant = n->left;
    else if ( plain(&t->node[n->right]) )
      constant = n->right;
    if ( constant >= 0 && ccm_header_is_integer(inv_inst_kind_type(d)) )
    {
      InvTree x;
      inv_make_binary_folded_subtree(t, constant == n->left ? n->right : n->left, &x);
      if ( multiply_result(&x, d, t->node[constant].value, 0) )
        splits = 0;        /* multiply_by_constant would have built the result */
    }
    count = inv_ccm1q_construct_72_arithmetic_pairs(lefts, rights, splits, d, firsts, seconds, max, no_mul_words, &d);
  }
  if ( ccm_header_is_integer(inv_inst_kind_type(d)) )
  {
    /* a chain of multiply_by_constant: a leaf on the left spine, its coefficient */
    int spine = t->root, ok;
    while ( spine >= 0 )
    {
      const InvTreeNode *s = &t->node[spine];
      InvTree leaf;
      int c;
      inv_make_binary_folded_subtree(t, spine, &leaf);
      ok = 1;
      c = chain_coefficient(t, t->root, &leaf, &ok);
      if ( ok && (c > 1 || c < -1) && !plain(&leaf.node[leaf.root]) && multiply_result(&leaf, d, c, t) )
      {
        InvTree k;
        k.count = 0;
        k.root = inv_inst_tree_add(&k, OP_CONST, d, c, -1, -1);
        na = inv_backend_convert_expression_type_arithmetic(&leaf, leaf.root, d, as, 256);
        nc = inv_backend_convert_expression_type_arithmetic(&k, k.root, d, cs, 256);
        count = add_pairs(as, na, cs, nc, d, firsts, seconds, count, max);
      }
      if ( s->opcode != OP_LSHIFT && s->opcode != OP_ADD && s->opcode != OP_NEG )
        break;
      spine = s->left;
    }
    /* r * 1 is r */
    if ( !plain(n) )
    {
      one.count = 0;
      one.root = inv_inst_tree_add(&one, OP_CONST, d, 1, -1, -1);
      na = inv_backend_convert_expression_type_arithmetic(t, t->root, d, as, 256);
      nc = inv_backend_convert_expression_type_arithmetic(&one, one.root, d, cs, 256);
      count = add_pairs(as, na, cs, nc, d, firsts, seconds, count, max);
    }
  }
  return count;
}

/* The driver's inverse (batch 142), from its code: both operands decayed (decay_operand) of
   an arithmetic conversion code (arithmetic_conversion_code; none is the "invalid type for"
   message, a trap stub: -1); for an integer common kind (ccm_header_is_integer) a constant
   operand against a variable one multiplies by the constant (both converted,
   backend_convert_expression_type, the variable first when the constant is on the left;
   multiply_by_constant: a product given ends it).  With the multiply rules (mul_bytes_rules,
   mul_words_rules) and not two constants, an integer common kind of 2 or 4 bytes
   (ccm_header_is_integer again) multiplies at half width (77 for words, 76 for bytes) when
   the operands' kinds (integer_kind_code) agree in sign (or one is a constant), and each
   wider operand is a constant that fits (fits_kind) the half width: both converted to the
   half kind (the first of integer_kind_list of that width, the sign of the variable),
   make_node with the common type; otherwise both converted and multiplied
   (make_binary_converted 74).  The operands' opcodes, flags and words are read where the
   forward reads them: from the decays' records, and from an in-place conversion's record
   after it.  So the trace, parsed once, gives the operands
   (inv_ccm1q_construct_74_member: 1, or 0). */
extern unsigned int mul_bytes_rules_74 __asm__("PTR_DAT_004b3cc8");
extern unsigned int mul_words_rules_74 __asm__("PTR_DAT_004b3d48");
extern short ccm_type_widths_74 __asm__("DAT_004bdb80");
extern int integer_kind_list_74[5] __asm__("DAT_004a1ca8");

typedef struct { unsigned int node, state, word; } NodeState74;   /* (an operand's opcode << 16 | flags and word as last read) */
static int unflagged_constant_74(const NodeState74 *s)
{
  return s->state >> 16 == 8 && !(s->state & 8);
}
static void converted_74(NodeState74 *s, const InvDriverCall *c)
{
  if ( c->value == s->node )   /* (converted in place: its state after) */
    s->state = c->e, s->word = c->out;
}

int inv_ccm1q_construct_74_member(const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count)
{
  const short *widths = &ccm_type_widths_74;
  NodeState74 left, right;
  unsigned int code, common, left_kind, right_kind, unsigned_bit;
  int k, half, q, kind_index;
  if ( count < 3 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)left_operand || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)right_operand || calls[2].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  left.node = calls[0].value, left.state = calls[0].c, left.word = calls[0].d;
  right.node = calls[1].value, right.state = calls[1].c, right.word = calls[1].d;
  if ( calls[2].a != left.node || calls[2].b != right.node )
    return 0;
  code = calls[2].value & 0xff;
  if ( !code )
    return -1;
  if ( count < 4 || calls[3].kind != INV_DRIVER_IS_INTEGER )
    return 0;
  common = calls[3].a, k = 4;
  if ( calls[3].value )
  {
    int constant_left = unflagged_constant_74(&left) && !unflagged_constant_74(&right), constant_right = unflagged_constant_74(&right) && !unflagged_constant_74(&left);
    if ( constant_left || constant_right )
    {
      NodeState74 *first = constant_left ? &right : &left, *second = constant_left ? &left : &right;
      if ( k + 2 >= count || calls[k].kind != INV_DRIVER_CONVERT || calls[k].a != first->node || calls[k].b != common || calls[k + 1].kind != INV_DRIVER_CONVERT
           || calls[k + 1].a != second->node || calls[k + 1].b != common || calls[k + 2].kind != INV_DRIVER_MUL_CONSTANT )
        return 0;
      converted_74(first, &calls[k]), converted_74(second, &calls[k + 1]);
      if ( constant_left ? calls[k + 2].a != calls[k + 1].value || calls[k + 2].b != calls[k].value
                         : calls[k + 2].a != calls[k + 1].value || calls[k + 2].b != calls[k].value )
        return 0;
      if ( calls[k + 2].value )
        return count == k + 3 && calls[k + 2].value == (unsigned int)value;
      k += 3;
    }
  }
  if ( mul_bytes_rules_74 && mul_words_rules_74 && !(left.state >> 16 == 8 && right.state >> 16 == 8) )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_IS_INTEGER || calls[k].a != common )
      return 0;
    if ( calls[k++].value && ((half = widths[code & 15]) == 2 || half == 4) )
    {
      half >>= 1;
      if ( k + 1 >= count || calls[k].kind != INV_DRIVER_INTEGER_KIND || calls[k].a != left.node || calls[k + 1].kind != INV_DRIVER_INTEGER_KIND
           || calls[k + 1].a != right.node )
        return 0;
      left_kind = calls[k].value & 0xff, right_kind = calls[k + 1].value & 0xff, k += 2;
      if ( !((left_kind ^ right_kind) & 0x20) || unflagged_constant_74(&right) || unflagged_constant_74(&left) )
      {
        int fits = 1;
        unsigned_bit = !unflagged_constant_74(&left) ? left_kind & 0x20 : right_kind & 0x20;
        if ( half < widths[left_kind & 15] )
        {
          if ( !unflagged_constant_74(&left) )
            fits = 0;
          else
          {
            if ( k >= count || calls[k].kind != INV_DRIVER_FITS_KIND || calls[k].a != left.word || (int)calls[k].b != 8 * half || (int)calls[k].c != !unsigned_bit )
              return 0;
            fits = calls[k++].value != 0;
          }
        }
        if ( fits && widths[right_kind & 15] > half )
        {
          if ( !unflagged_constant_74(&right) )
            fits = 0;
          else
          {
            if ( k >= count || calls[k].kind != INV_DRIVER_FITS_KIND || calls[k].a != right.word || (int)calls[k].b != 8 * half || (int)calls[k].c != !unsigned_bit )
              return 0;
            fits = calls[k++].value != 0;
          }
        }
        if ( fits )
        {
          for ( kind_index = 0, q = -1; integer_kind_list_74[kind_index]; ++kind_index )
            if ( widths[integer_kind_list_74[kind_index]] == half )
            {
              q = integer_kind_list_74[kind_index];
              break;
            }
          if ( q >= 0 )
            return count == k + 3 && calls[k].kind == INV_DRIVER_CONVERT && calls[k].a == right.node && (calls[k].d & 0xffff) == (unsigned_bit | (unsigned int)q)
                   && calls[k + 1].kind == INV_DRIVER_CONVERT && calls[k + 1].a == left.node && calls[k + 1].b == calls[k].b && calls[k + 2].kind == INV_DRIVER_MAKE_NODE
                   && calls[k + 2].a == (unsigned int)(77 - (half == 1)) && calls[k + 2].b == calls[k + 1].value && calls[k + 2].c == calls[k].value
                   && calls[k + 2].d == common && calls[k + 2].value == (unsigned int)value;
        }
      }
    }
  }
  return count == k + 3 && calls[k].kind == INV_DRIVER_CONVERT && calls[k].a == right.node && calls[k].b == common && calls[k + 1].kind == INV_DRIVER_CONVERT
         && calls[k + 1].a == left.node && calls[k + 1].b == common && calls[k + 2].kind == INV_DRIVER_BINARY_CONVERTED && calls[k + 2].a == 74
         && calls[k + 2].b == calls[k + 1].value && calls[k + 2].c == calls[k].value && calls[k + 2].value == (unsigned int)value;
}

/* MUL_WORDS 77 / MUL_BYTES 76 (ccm1q_construct_74 0040d7ed at 84-125): the parser's product of two operands holding half
   the common type's width, each converted to the half type (backend_convert_expression_type(_, half_type)) and the node
   made of the common type (make_node(77 - (half_width == 1), narrow_left, narrow_right, common_type)).  So a node of
   either opcode has its classes of the full width (4 bytes for 77, 2 for 76) and both operands of the half one: the
   operands' classes narrowed to them (*left, *right), 0 when a side has none (the product of a wider value is
   MULTIPLY 74's: `1461 * (nYear + 4800 + t)` in the recorded example, MULU.L of two long values, the IR's 0x4a
   nodes in analysis/phase12/traces/subexpression-action-v1.txt).  Traced: the original compiler trace
   analysis/phase12/traces/mul-words-v1.txt, the original compiler trace (switch
   construct_74_half_operands).
   O(1) */
int inv_ccm1q_construct_74_half_operands(int opcode, unsigned int classes, unsigned int *left, unsigned int *right)
{
  InvValueSet half, full;
  unsigned int h = 0, f = 0;
  int k, width = opcode == 77 ? 2 : 1;
  if ( (opcode != 76 && opcode != 77) || inv_rules_off("construct_74_half_operands") )
    return 1;
  inv_class_size_bytes(width, &half), inv_class_size_bytes(2 * width, &full);
  for ( k = 0; k < half.count; ++k )
    h |= 1u << half.value[k];
  for ( k = 0; k < full.count; ++k )
    f |= 1u << full.value[k];
  if ( !(classes & f) || !(*left & h) || !(*right & h) )
    return 0;
  *left &= h, *right &= h;
  return 1;
}
