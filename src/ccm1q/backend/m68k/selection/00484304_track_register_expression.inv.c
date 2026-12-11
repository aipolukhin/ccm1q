/* Inverse of track_register_expression (00484304), from its code: an expression that reads a
   volatile (reads_volatile) or is a bit field (header_is_bit_field) is not tracked, the value
   the test's.  A register expression (opcode 10) whose register is not part of
   ccm_internal_stack_adjustment: its size (sizeof_units); every reuse entry of its register
   with an expression of that size (sizeof_units) gives the tracked register the entry's
   expression, class and mask (trkreg, not a duplicate); a tracked register in
   registers_taken gets the expression too under the expression's register (+0x1c the
   tracked register during that call: trkreg, duplicate); an expression register in
   registers_taken is tracked for the register (trkreg, duplicate), the value its; else the
   value its register's mask.  An indirection (19) through a register: every entry of that
   register with a compatible type (types_compatible of the pointer's type copy) gives an
   indirection through a copy of the entry's expression typed as the pointer
   (backend_copy_expression_node, make_pointer_type, backend_copy_expression_node), its
   class (backend_type_class, or +0x2c for flagged ones) merged with the entry's
   (alias_class_merge), tracked for the register (trkreg); then like a register.  Another is
   tracked as it is (trkreg, duplicate).  So the trace (the tests, the sizes, trkreg's
   pre-order records, the copies, the merges), the reuse entries at entry (their order:
   trkreg pushes ahead of them) and the masks give the value
   (inv_track_register_expression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_track[24] __asm__("DAT_004bc490");
extern unsigned int registers_taken_track __asm__("DAT_004bdc24");
extern unsigned int ccm_internal_stack_adjustment_track __asm__("DAT_004bc78c");

static int trkreg_is(const InvDriverCall *c, int tracked_register, unsigned int expression, int duplicate, int memory_class, unsigned int dependency_mask)
{
  return c->kind == INV_DRIVER_TRKREG && (int)c->a == tracked_register && c->b == expression && (int)c->c == duplicate && (int)(signed char)c->d == memory_class
         && c->e == dependency_mask;
}

int inv_track_register_expression_member(int tracked_register, const unsigned char *tracked_expression, const unsigned int *entries_at_entry,
                                         unsigned int value, const InvDriverCall *calls, int count)
{
  const unsigned int *entry;
  unsigned int expression = (unsigned int)tracked_expression, final_register;
  int k = 0;
  if ( tracked_register < 0 || tracked_register >= 24 || count < 1 || calls[0].kind != INV_DRIVER_READS_VOLATILE || calls[0].a != expression )
    return 0;
  if ( calls[0].value )
    return count == 1 && value == calls[0].value;
  if ( count < 2 || calls[1].kind != INV_DRIVER_IS_BIT_FIELD || calls[1].a != expression )
    return 0;
  if ( calls[1].value )
    return count == 2 && value == calls[1].value;
  k = 2;
  if ( tracked_expression[10] == 10 )
  {
    unsigned int expression_register = *(const unsigned int *)(tracked_expression + 28), expression_size;
    if ( expression_register >= 24 )
      return 0;
    if ( ccm_internal_stack_adjustment_track && (register_masks_track[expression_register] & ccm_internal_stack_adjustment_track) )
      return count == 2 && value == register_masks_track[expression_register];
    if ( k >= count || calls[k].kind != INV_DRIVER_SIZEOF || calls[k].a != expression )
      return 0;
    expression_size = calls[k++].value;
    for ( entry = entries_at_entry; entry; entry = (const unsigned int *)entry[0] )
    {
      if ( *(const short *)(entry + 2) != (int)expression_register )
        continue;
      if ( k >= count || calls[k].kind != INV_DRIVER_SIZEOF || calls[k].a != entry[3] )
        return 0;
      if ( calls[k++].value != expression_size )
        continue;
      if ( k >= count || !trkreg_is(&calls[k], tracked_register, entry[3], 0, (signed char)((const unsigned char *)entry)[10], entry[4]) )
        return 0;
      ++k;
    }
    if ( register_masks_track[tracked_register] & registers_taken_track )
    {
      if ( k >= count || !trkreg_is(&calls[k], (int)expression_register, expression, 1, 0, 0) || calls[k].out != (unsigned int)tracked_register )
        return 0;
      ++k;
    }
    final_register = expression_register;
  }
  else
  {
    const unsigned char *pointer = (const unsigned char *)*(const unsigned int *)(tracked_expression + 28);
    unsigned int pointer_register, own_class, flags = *(const unsigned short *)(tracked_expression + 8);
    if ( tracked_expression[10] != 19 || pointer[10] != 10 )
      return count == 3 && trkreg_is(&calls[2], tracked_register, expression, 1, 0, 0) && calls[2].value == value;
    pointer_register = *(const unsigned int *)(pointer + 28);
    if ( pointer_register >= 24 )
      return 0;
    for ( entry = entries_at_entry; entry; entry = (const unsigned int *)entry[0] )
    {
      const InvDriverCall *test, *base_copy, *pointer_type, *indirection, *merge;
      if ( *(const short *)(entry + 2) != (int)pointer_register )
        continue;
      if ( k >= count || (test = &calls[k])->kind != INV_DRIVER_TYPES_COMPATIBLE || test->b != entry[3] || test->c != ((const unsigned int *)pointer)[0]
           || test->d != ((const unsigned int *)pointer)[1] )
        return 0;
      ++k;
      if ( !test->value )
        continue;
      if ( k + 3 >= count || (base_copy = &calls[k])->kind != INV_DRIVER_COPY_NODE || base_copy->a != entry[3] || (pointer_type = &calls[k + 1])->kind != INV_DRIVER_MAKE_POINTER
           || pointer_type->a != test->a || (indirection = &calls[k + 2])->kind != INV_DRIVER_COPY_NODE || indirection->a != expression )
        return 0;
      k += 3;
      if ( (flags & 3) || !(flags & 4) )   /* (the copy's class, or a flagged one's +0x2c) */
      {
        if ( k >= count || calls[k].kind != INV_DRIVER_TYPE_CLASS || calls[k].a != indirection->value )
          return 0;
        own_class = calls[k++].value;
      }
      else
        own_class = *(const unsigned int *)(tracked_expression + 44);
      if ( k + 1 >= count || (merge = &calls[k])->kind != INV_DRIVER_ALIAS_MERGE || (int)merge->a != (signed char)((const unsigned char *)entry)[10]
           || merge->b != own_class )
        return 0;
      if ( !trkreg_is(&calls[k + 1], tracked_register, indirection->value, 0, (signed char)merge->value, entry[4]) )
        return 0;
      k += 2;
    }
    final_register = pointer_register;
  }
  if ( register_masks_track[final_register] & registers_taken_track )
    return count == k + 1 && trkreg_is(&calls[k], tracked_register, expression, 1, 0, 0) && calls[k].value == value;
  return count == k && value == register_masks_track[final_register];
}
