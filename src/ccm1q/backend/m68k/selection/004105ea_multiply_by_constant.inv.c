/* Inverse of multiply_by_constant (004105ea), from its code: the multiplier is the constant's
   word in its size (backend_type_size_bytes); the term limit opt_10 / opt_12 (0xffff none) or
   the target's multiply methods for 4 / 2 bytes; the magnitude's bits below its top one count
   the add terms, the bits of its negation the subtract terms.  A zero multiplier keeps the
   operand's effects (effects_of) with a 0 (make_int_constant; ccm1q_construct_49_50 with the
   effects); one is the operand (negated for a negative multiplier: make_negate).  Within the
   limit (or opt_53 / opt_54) the operand is copied (copy_expression_tree), or held in a
   temporary first when both kinds of terms are needed and it has effects or is not a simple
   leaf (has_side_effects; make_temporary of its type, the temporary's copy assigned it:
   make_assignment 51); then shifts and adds (or, with fewer subtract terms or opt_54 and not
   opt_53, shifts and subtracts of negated copies) from the top bit down (make_int_constant,
   ccm1q_construct_81_82 82, copy_expression_tree, make_negate, ccm1q_construct_72), a final
   shift, the product negated for a negative multiplier; beyond the limit 0 (no product).  So
   the constant, the options and the trace, parsed once in the bits' order, give the value
   (inv_multiply_by_constant_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short opt_10_multiply __asm__("DAT_004be650");
extern short opt_12_multiply __asm__("DAT_004be652");
extern int multiply_method_a_multiply __asm__("DAT_004a1cbc");
extern int multiply_method_b_multiply __asm__("DAT_004a1cc0");
extern char opt_53_multiply __asm__("DAT_004be693");
extern char opt_54_multiply __asm__("DAT_004be694");
extern char temporaries_closed_multiply __asm__("DAT_004bd6c0");
extern char backend_opcode_class_flags_multiply[98] __asm__("DAT_004bd5a0");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a shift of the product by a count: the constant and the shift node; the product after */
static int shifted(const InvDriverCall *calls, int count, int *k, unsigned int *product, int shift)
{
  if ( !record_is(calls, count, *k, INV_DRIVER_INT_CONSTANT, (unsigned int)shift) || !record_is(calls, count, *k + 1, INV_DRIVER_CONSTRUCT, 0x40d1b4)
       || calls[*k + 1].b != 82 || calls[*k + 1].c != *product || calls[*k + 1].d != calls[*k].value )
    return 0;
  *product = calls[*k + 1].value, *k += 2;
  return 1;
}

int inv_multiply_by_constant_member(const unsigned int *constant_node, unsigned int operand, unsigned int value, const InvDriverCall *calls, int count)
{
  unsigned int multiplier = constant_node[7], bit, magnitude, negated, product;
  int k = 0, bytes, limit, top = 0, adds = 0, subs = 0, position, negative, shift;
  if ( !record_is(calls, count, k, INV_DRIVER_TYPE_SIZE, (unsigned int)constant_node) )
    return 0;
  bytes = (int)calls[k++].value;
  if ( bytes == 4 )
    limit = opt_10_multiply ? ((unsigned short)opt_10_multiply == 0xffff ? 0 : (unsigned short)opt_10_multiply) : multiply_method_a_multiply;
  else
    limit = opt_12_multiply ? ((unsigned short)opt_12_multiply == 0xffff ? 0 : (unsigned short)opt_12_multiply) : multiply_method_b_multiply;
  position = 8 * bytes - 1, bit = 1u << (8 * bytes - 1);
  negative = (bit & multiplier) != 0;
  magnitude = negative ? (unsigned int)-(int)multiplier : multiplier, negated = (unsigned int)-(int)magnitude;
  if ( !magnitude )
  {
    unsigned int effects;
    if ( !record_is(calls, count, k, INV_DRIVER_EFFECTS_OF, operand) || !record_is(calls, count, k + 1, INV_DRIVER_INT_CONSTANT, 0) )
      return 0;
    effects = calls[k].value, k += 2;
    if ( !effects )
      return count == k && value == calls[k - 1].value;
    return count == k + 1 && record_is(calls, count, k, INV_DRIVER_CONSTRUCT, 0x40d010) && calls[k].b == 49 && calls[k].c == effects
           && calls[k].d == calls[k - 1].value && calls[k].value == value;
  }
  if ( magnitude == 1 )
  {
    if ( !negative )
      return count == k && value == operand;
    return count == k + 1 && record_is(calls, count, k, INV_DRIVER_MAKE_NEGATE, operand) && calls[k].value == value;
  }
  for ( ; bit; bit >>= 1, --position )
  {
    if ( bit & magnitude )
    {
      if ( top )
        ++adds;
      else
        top = position;
    }
    if ( top && (bit & negated) )
      ++subs;
  }
  if ( !(opt_53_multiply || opt_54_multiply || limit >= adds || limit >= subs) )
    return count == k && value == 0;
  {
    int simple = temporaries_closed_multiply || !adds || !subs;
    if ( !simple )
    {
      const unsigned char *node = (const unsigned char *)operand;
      if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, operand) )
        return 0;
      simple = !calls[k++].value
               && (node[10] != 19 || (backend_opcode_class_flags_multiply[(signed char)((const unsigned char *)*(const unsigned int *)(node + 28))[10]] & 0x10))
               && (node[10] == 19 || (backend_opcode_class_flags_multiply[(signed char)node[10]] & 0x10));
    }
    if ( simple )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_COPY_TREE, operand) )
        return 0;
      product = calls[k++].value;
    }
    else
    {
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_TEMPORARY, calls[k].a) || calls[k].c != ((const unsigned int *)operand)[0]
           || !record_is(calls, count, k + 1, INV_DRIVER_COPY_TREE, calls[k].value) || !record_is(calls, count, k + 2, INV_DRIVER_MAKE_ASSIGNMENT, 51)
           || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != operand )
        return 0;
      product = calls[k + 2].value, operand = calls[k].value, k += 3;
    }
  }
  if ( !opt_53_multiply && (opt_54_multiply || subs < adds) )
  {
    int nothing_subtracted = 1;
    shift = 1;
    for ( bit = 1u << (top - 1); bit; bit >>= 1 )
    {
      ++shift;
      if ( bit & negated )
      {
        if ( !shifted(calls, count, &k, &product, shift) || !record_is(calls, count, k, INV_DRIVER_COPY_TREE, operand)
             || !record_is(calls, count, k + 1, INV_DRIVER_MAKE_NEGATE, calls[k].value) || !record_is(calls, count, k + 2, INV_DRIVER_CONSTRUCT, 0x40d422)
             || calls[k + 2].b != product || calls[k + 2].c != calls[k + 1].value )
          return 0;
        product = calls[k + 2].value, k += 3, shift = 0, nothing_subtracted = 0;
      }
    }
    if ( nothing_subtracted )
      --shift;
    if ( shift && !shifted(calls, count, &k, &product, shift) )
      return 0;
  }
  else
  {
    shift = 0;
    for ( bit = 1u << (top - 1); bit; bit >>= 1 )
    {
      ++shift;
      if ( bit & magnitude )
      {
        if ( !shifted(calls, count, &k, &product, shift) || !record_is(calls, count, k, INV_DRIVER_COPY_TREE, operand)
             || !record_is(calls, count, k + 1, INV_DRIVER_CONSTRUCT, 0x40d422) || calls[k + 1].b != product || calls[k + 1].c != calls[k].value )
          return 0;
        product = calls[k + 1].value, k += 2, shift = 0;
      }
    }
    if ( shift && !shifted(calls, count, &k, &product, shift) )
      return 0;
  }
  if ( negative )
    return count == k + 1 && record_is(calls, count, k, INV_DRIVER_MAKE_NEGATE, product) && calls[k].value == value;
  return count == k && value == product;
}
