/* Inverse of the binary node builder 0040c91a (make_binary_folded), from its code:

     both operands integer or floating constants: folded (+ * & ^ |) into one constant;
     a constant first operand: swapped to the second place;
     a constant second operand: (x + c1) + c2 -> x + (c1 + c2); x & -1 -> x;
       x ^ -1 -> ~x; x + 0, x | 0, x ^ 0 -> x; x * 0, x & 0 -> COMMA(x, 0);
       (y op c1) op c2 reassociated;
     else make_node(op, first, second) with the constant first for *, for + when
       |c| > DAT_004ae820, for the other operators unless the mask test (0040cfb8).

   inv_make_binary_folded returns the operand pairs of a node the builder made without folding:
   the node's children in their order, and swapped when one of them is an integer
   constant (the builder puts a constant where its rule says, whichever came first).
   Folded results (a constant, x itself, x + (c1 + c2), COMMA(x, 0)) keep no trace of
   the original operands: the caller reports them as folded. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int plain_constant(const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  return n->opcode == OP_CONST && !(n->flags & 8) && !inv_inst_kind_type(n->kind)->derivation_count
         && (inv_inst_kind_type(n->kind)->kind_qualifiers & 0xf) >= 2 && (inv_inst_kind_type(n->kind)->kind_qualifiers & 0xf) <= 5;
}

/* t's subtree i appended to out; its index there (-1 if out is full) */
int inv_make_binary_folded_tree_copy_into(InvTree *out, const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int l = n->left >= 0 ? inv_make_binary_folded_tree_copy_into(out, t, n->left) : -1;
  int r = n->right >= 0 ? inv_make_binary_folded_tree_copy_into(out, t, n->right) : -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* t's subtree i as a tree of its own */
void inv_make_binary_folded_subtree(const InvTree *t, int i, InvTree *out)
{
  out->count = 0;
  out->root = i >= 0 ? inv_make_binary_folded_tree_copy_into(out, t, i) : -1;
}

int inv_make_binary_folded(int opcode, const InvTree *t, InvTree *lefts, InvTree *rights, int max)
{
  const InvTreeNode *n = &t->node[t->root];
  int count = 0;
  if ( n->opcode != opcode || n->left < 0 || n->right < 0 || max < 1 )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &lefts[count]);
  inv_make_binary_folded_subtree(t, n->right, &rights[count]);
  ++count;
  if ( (plain_constant(t, n->left) || plain_constant(t, n->right)) && count < max )
  {
    inv_make_binary_folded_subtree(t, n->right, &lefts[count]);
    inv_make_binary_folded_subtree(t, n->left, &rights[count]);
    ++count;
  }
  return count;
}

/* The trace inverse of make_binary_folded, from its code, the loop and its own recursion
   (a direct call: its records inline) parsed once in the code's order.  Two plain constants
   (opcode 8 without flag 8): + and * of integers (header_is_integer of the first) in the first
   constant's word, of floating ones by ccm_add_fp / ccm_multiply_fp (their records: the first's
   words before), & ^ | in the word, then normalize_constant of it (its record: the word after
   the operation); the value the first.  A constant first swapped second.  An integer constant
   second (header_is_integer): not zero, for + of an integer ADD the ADD's constant operand
   (right, else left) takes the sum when it fits its kind (integer_kind_code, fits_kind at 8 *
   ccm_type_widths, signed without bit 0x20): the value the first; else the type's mask
   (backend_type_size_bytes, low_bit_masks) all set: & the first, ^ its complement
   (make_complement) converted to the first's type (backend_convert_expression_type); zero: + |
   ^ the first, & * a COMMA of the two (ccm1q_construct_49_50 49).  A floating constant second
   zero (nonzero): + the first, * the COMMA.  While the first is a node of the opcode (for + and
   * not floating: header_is_floating when +0x24 is set) with a plain constant operand and the
   second a plain constant: its other operand and its constant converted to the second's type,
   the constant folded with the second by the recursion, the loop again.  Last an integer
   constant second put first for *, for + above add_constant_first_threshold, for the others
   unless keep_single_bit_constant_second and it or its complement a single bit
   (is_single_bit_in 0..32); make_node of the opcode, the two, the second's type.  So the
   operands, the opcode and the trace give the value, and the words the call changed: a
   constant the call converted checked against its conversion's word, any other listed with
   its words before as a family ((word & care) == bits: + and ^ one, & and | the bits outside
   the constant free, * the word times the constant's odd part's inverse modulo 2^(32 - its
   trailing zeros)) (inv_make_binary_folded_member: 1, or 0). */
extern int low_bit_masks_folded[34] __asm__("DAT_004b5550");
extern short ccm_type_widths_folded[] __asm__("DAT_004bdb80");
extern unsigned int add_constant_first_threshold_folded __asm__("DAT_004ae820");
extern char keep_single_bit_constant_second_folded __asm__("DAT_004ae82c");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int plain(const InvNode *n)
{
  return n->opcode_0a == 8 && !(n->flags_08 & 8);
}

/* the words w with op(w, constant) == after, as (w & care) == bits; 0 none */
static int word_before(int opcode, unsigned int constant, unsigned int after, unsigned int *care, unsigned int *bits)
{
  unsigned int odd, inverse;
  int zeros, k;
  *care = 0xffffffffu, *bits = after;
  switch ( opcode )
  {
    case 'H':
      *bits = after - constant;
      return 1;
    case 'T':
      *bits = after ^ constant;
      return 1;
    case 'S':
      *care = constant;
      return !(after & ~constant);
    case 'U':
      *care = ~constant, *bits = after & ~constant;
      return !(constant & ~after);
    case 'J':
      if ( !constant )
      {
        *care = 0, *bits = 0;
        return !after;
      }
      zeros = __builtin_ctz(constant), odd = constant >> zeros;
      if ( zeros && after << (32 - zeros) )
        return 0;
      for ( inverse = odd, k = 0; k < 5; ++k )   /* (Newton's step doubles the bits correct: 3, 6, .. 96) */
        inverse *= 2 - odd * inverse;
      *care = 0xffffffffu >> zeros, *bits = (after >> zeros) * inverse & *care;
      return 1;
    default:
      return 1;
  }
}

/* a word the call changed: a node the call converted checked against its conversion's word, another listed */
static int changed_word(unsigned int node, const InvDriverCall *made, unsigned int care, unsigned int bits, int high_known, unsigned int high,
                        InvFoldedWord *changed, int *changes, int max)
{
  if ( made )
    return made->value == node && (made->out & care) == bits;
  if ( *changes >= max )
    return 0;
  changed[*changes].node = node, changed[*changes].care = care, changed[*changes].bits = bits, changed[*changes].high_known = high_known,
  changed[*changes].high = high, ++*changes;
  return 1;
}

static int folded(int opcode, const InvNode *first, const InvNode *second, const InvDriverCall *first_made, const InvDriverCall *calls, int count, int *at,
                  unsigned int *value, InvFoldedWord *changed, int *changes, int max)
{
  const InvNode *first_node, *swap, *addend, *inner_operand, *inner_constant;
  const InvDriverCall *conversion;
  unsigned int care, bits, mask, magnitude, constant, folded_addend, inner_value;
  int k = *at, size, kind, swapped;
  for ( ;; )
  {
    first_node = first;
    if ( plain(first) && plain(second) )
    {
      int floating = 0;
      unsigned int before_low = 0, before_high = 0;
      if ( opcode == 'H' || opcode == 'J' )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)first) )
          return 0;
        if ( !calls[k++].value )
        {
          if ( !record_is(calls, count, k, opcode == 'H' ? INV_DRIVER_FP_ADD : INV_DRIVER_FP_MULTIPLY, (unsigned int)&first->left_1c)
               || calls[k].b != (unsigned int)&first->left_1c || calls[k].c != (unsigned int)&second->left_1c )
            return 0;
          floating = 1, before_low = calls[k].d, before_high = calls[k].e, ++k;
        }
      }
      if ( !record_is(calls, count, k, INV_DRIVER_NORMALIZE, (unsigned int)first) )
        return 0;
      if ( floating )
        care = 0xffffffffu, bits = before_low;
      else if ( !word_before(opcode, second->left_1c, calls[k].d, &care, &bits) )
        return 0;
      if ( !changed_word((unsigned int)first, first_made, care, bits, 1, floating ? before_high : calls[k].e, changed, changes, max) )
        return 0;
      *at = k + 1, *value = (unsigned int)first;
      return 1;
    }
    if ( first->opcode_0a == 8 )
      swap = first, first = second, second = swap, first_node = first, first_made = 0;
    if ( plain(second) && record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)second) && calls[k].value )
    {
      ++k;
      if ( second->left_1c )
      {
        if ( opcode == 72 )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)first_node) )
            return 0;
          if ( calls[k++].value && first_node->opcode_0a == 72 )
          {
            addend = (const InvNode *)first_node->right_20;
            if ( !plain(addend) )
              addend = (const InvNode *)first->left_1c;
            if ( plain(addend) )
            {
              if ( !record_is(calls, count, k, INV_DRIVER_INTEGER_KIND, (unsigned int)addend) )
                return 0;
              kind = (int)(calls[k++].value & 0xff);
              if ( kind & 0xf )
              {
                if ( k >= count || calls[k].kind != INV_DRIVER_FITS_KIND || calls[k].b != 8u * (unsigned int)ccm_type_widths_folded[kind & 0xf]
                     || calls[k].c != !(kind & 0x20) )
                  return 0;
                folded_addend = calls[k].a;   /* (the operand's word plus the constant) */
                if ( calls[k++].value )
                {
                  if ( addend->left_1c != folded_addend
                       || !changed_word((unsigned int)addend, 0, 0xffffffffu, folded_addend - second->left_1c, 0, 0, changed, changes, max) )
                    return 0;
                  *at = k, *value = (unsigned int)first;
                  return 1;
                }
                if ( folded_addend != addend->left_1c + second->left_1c )
                  return 0;
              }
            }
          }
        }
        first_node = first;
        if ( !record_is(calls, count, k, INV_DRIVER_TYPE_SIZE, (unsigned int)second) )
          return 0;
        size = (int)calls[k++].value;
        if ( 8 * size < 0 || 8 * size >= 34 )
          return 0;
        mask = (unsigned int)low_bit_masks_folded[8 * size];
        if ( (mask & second->left_1c) == mask )
        {
          if ( opcode == 83 )
          {
            *at = k, *value = (unsigned int)first;
            return 1;
          }
          if ( opcode == 84 )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_COMPLEMENT, (unsigned int)first)
                 || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value) || (calls[k + 1].d & 0xffff) != *(const unsigned short *)first )
              return 0;
            *at = k + 2, *value = calls[k + 1].value;
            return 1;
          }
        }
      }
      else
      {
        if ( opcode == 72 || opcode == 85 || opcode == 84 )
        {
          *at = k, *value = (unsigned int)first;
          return 1;
        }
        if ( opcode == 83 || opcode == 74 )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_CONSTRUCT, 0x40d010) || calls[k].b != 49 || calls[k].c != (unsigned int)first
               || calls[k].d != (unsigned int)second )
            return 0;
          *at = k + 1, *value = calls[k].value;
          return 1;
        }
      }
    }
    else if ( plain(second) )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)second) )
        return 0;
      ++k;
      if ( !record_is(calls, count, k, INV_DRIVER_NONZERO, (unsigned int)&second->left_1c) )
        return 0;
      if ( !calls[k++].value )
      {
        if ( opcode == 72 )
        {
          *at = k, *value = (unsigned int)first;
          return 1;
        }
        if ( opcode == 74 )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_CONSTRUCT, 0x40d010) || calls[k].b != 49 || calls[k].c != (unsigned int)first
               || calls[k].d != (unsigned int)second )
            return 0;
          *at = k + 1, *value = calls[k].value;
          return 1;
        }
      }
    }
    if ( (int)(signed char)first_node->opcode_0a != opcode )
      break;
    if ( (opcode == 72 || opcode == 74) && first_node->third_24 )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_FLOATING, (unsigned int)first_node) )
        return 0;
      if ( calls[k++].value )
        break;
    }
    if ( !plain(second) )
      break;
    inner_operand = (const InvNode *)first_node->left_1c, inner_constant = (const InvNode *)first_node->right_20;
    if ( inner_operand->opcode_0a == 8 )
      inner_operand = (const InvNode *)first_node->right_20, inner_constant = (const InvNode *)first_node->left_1c;
    if ( !plain(inner_constant) )
      break;
    if ( !record_is(calls, count, k, INV_DRIVER_CONVERT, (unsigned int)inner_operand) || (calls[k].d & 0xffff) != *(const unsigned short *)second
         || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, (unsigned int)inner_constant) || calls[k + 1].b != calls[k].b
         || (calls[k + 1].d & 0xffff) != *(const unsigned short *)second )
      return 0;
    conversion = &calls[k], k += 2;
    if ( !folded(opcode, (const InvNode *)conversion[1].value, second, &conversion[1], calls, count, &k, &inner_value, changed, changes, max) )
      return 0;
    second = (const InvNode *)inner_value, first = (const InvNode *)conversion[0].value, first_made = &conversion[0];
  }
  swapped = 0;
  if ( second->opcode_0a == 8 && !(second->flags_08 & 8) )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)second) )
      return 0;
    if ( calls[k++].value )
    {
      constant = second->left_1c, magnitude = (int)constant < 0 ? -constant : constant;
      if ( opcode == 74 || (opcode == 72 && magnitude > add_constant_first_threshold_folded) || (opcode != 72 && !keep_single_bit_constant_second_folded) )
        swapped = 1;
      else if ( opcode != 72 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_SINGLE_BIT, constant) || calls[k].b != 0 || calls[k].c != 32 )
          return 0;
        if ( !calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_SINGLE_BIT, ~constant) || calls[k].b != 0 || calls[k].c != 32 )
            return 0;
          swapped = !calls[k++].value;
        }
      }
    }
  }
  if ( swapped )
    swap = second, second = first, first = swap;
  if ( !record_is(calls, count, k, INV_DRIVER_MAKE_NODE, (unsigned int)(opcode & 0xff)) || calls[k].b != (unsigned int)first || calls[k].c != (unsigned int)second
       || calls[k].d != (unsigned int)second )
    return 0;
  *at = k + 1, *value = calls[k].value;
  return 1;
}

int inv_make_binary_folded_member(int opcode, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count,
                                  InvFoldedWord *changed, int *changes, int max)
{
  unsigned int got;
  int k = 0;
  *changes = 0;
  return folded(opcode, first, second, 0, calls, count, &k, &got, changed, changes, max) && k == count && got == (unsigned int)value;
}

/* a generated tree the parser cannot have made: make_binary_folded folds an addition, a product, &, ^ or | of two
   constants (none a frame offset, flag 8) into one, every binary node the parser builds.  A temporary's value put back
   (the core's gen_temporaries) beside a constant makes one where the backend added it after opt_freq (a narrowed read's
   byte offset, `1(A0)` of a short read's low byte: crunch's widened AND has the wide read for it).  1 when the tree has
   such a node.  O(nodes) time, O(depth) stack */
int inv_make_binary_folded_unfolded(const InvGenTree *t, int i)
{
  const InvGenNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( (n->opcode == 72 || n->opcode == 74 || n->opcode == 83 || n->opcode == 84 || n->opcode == 85) && n->left >= 0 && n->right >= 0
       && t->node[n->left].opcode == 8 && !(t->node[n->left].flags & 8) && t->node[n->right].opcode == 8 && !(t->node[n->right].flags & 8) )
    return 1;
  return inv_make_binary_folded_unfolded(t, n->left) || inv_make_binary_folded_unfolded(t, n->right);
}
