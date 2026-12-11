/* Inverse of convert_for_assignment (0040bcb5), from its code: a reference target
   (derivation_has_kind8) is cxx_initialize_reference's (a trap here).  Else the node decayed
   (decay_operand) and the arithmetic conversion code of the target and the decayed node's type
   (arithmetic_conversion_code).  With no code: two pointers (header_is_pointer of both) are
   compared (types_assignable mode 4), "different pointer types" reported
   (diagnostic_context_text of the argument index, report_format_0x12) unless assignable or the
   value a null pointer constant (one derivation of kind 1, a constant 8 without flag 8, word
   0); an integer target and a pointer value cast with the warning "%scasting to %s" (describe_type_for_message, diagnostic_context_text, report_warning_with_two_texts); a target not a
   pointer, or a pointer with a value not an integer (header_is_integer), a struct (type_base_code
   10) assignable in mode 0 the decayed node itself, any other an error (traps); a pointer target
   and an integer value: not a constant 0 the casting warning, a constant 0 for an argument the
   implicit cast warning (warning_enabled of opt_19; describe_type_for_message,
   diagnostic_context_text, report_format2_0x1b).  Each then converted to the target
   (backend_convert_expression_type).  With a code: for an argument the target its promotion's
   type (argument_promotion_code, a byte and a 0), the implicit cast warning for an argument
   with differing promotions (the described warning, report_format2_0x1b); the truncation warning for a long value (integer_kind_code
   5) into a shorter integer kind (2..4: ranks 1..3) unless the value a constant fitting the
   kind's width (constant_fits_width of the word and 8 * ccm_type_widths): the argument's
   context (diagnostic_context_text) and report_warning_with_text, a kind outside
   2..5 an uninitialized rank (refused); then the conversion to the target.  The C++ dialect
   (opt_50) is refused.  So the target, the node, the argument index and the trace, parsed once
   in the code's order, give the value (inv_convert_for_assignment_member: 1, 0 or -1 for a
   trap's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_assignment __asm__("DAT_004be690");
extern char opt_19_assignment __asm__("DAT_004be659");
extern unsigned char implicit_cast_warning_assignment[] __asm__("DAT_004a1a88");
extern unsigned char truncation_warning_assignment[] __asm__("DAT_004a1a58");
extern short ccm_type_widths_assignment[] __asm__("DAT_004bdb80");
extern char str_different_pointer_types_assignment[] __asm__("s_%sdifferent_pointer_types_004a1b20");
extern char str_casting_to_assignment[] __asm__("s_%scasting_to_%s_004a1b50");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a warning naming the target type: its words (describe_type_for_message), the argument's
   context (diagnostic_context_text), the message with the two (the record of the reporter);
   the trace position after, -1 not so */
static int described_warning(const InvDriverCall *calls, int count, int k, unsigned int first, int argument_index, int kind, unsigned int format)
{
  unsigned int text, context;
  if ( !record_is(calls, count, k, INV_DRIVER_DESCRIBE_TYPE, first) )
    return -1;
  text = calls[k++].value;
  if ( !record_is(calls, count, k, INV_DRIVER_DIAG_CONTEXT, (unsigned int)argument_index) )
    return -1;
  context = calls[k++].value;
  if ( !record_is(calls, count, k, kind, format) || calls[k].b != context || calls[k].c != text )
    return -1;
  return k + 1;
}

static int warning_on(const unsigned char *message)
{
  InvValueSet forced;
  inv_warning_enabled(message, 1, &forced);
  return inv_ccm_is_address_register_id_value_set_has(&forced, opt_19_assignment);
}

/* the conversion of the decayed node to the target (its first word at the entry), the value its, the last record */
static int converted(const InvDriverCall *calls, int count, int k, unsigned int decayed, int target_known, unsigned int target, unsigned int word,
                     unsigned int value)
{
  return k + 1 == count && record_is(calls, count, k, INV_DRIVER_CONVERT, decayed) && (!target_known || calls[k].b == target)
         && (calls[k].d & 0xffff) == word && calls[k].value == value;
}

int inv_convert_for_assignment_member(const void *first, const void *node, int argument_index, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int decayed, first_word, second_word, opcode, flags, word, target_word;
  int k = 0, code, null_constant, zero_constant, enter, target_kind;
  if ( opt_50_dialect_assignment )
    return -1;
  if ( !record_is(calls, count, k, INV_DRIVER_KIND8, (unsigned int)first) )
    return 0;
  if ( calls[k++].value )
    return -1;   /* (cxx_initialize_reference) */
  if ( !record_is(calls, count, k, INV_DRIVER_DECAY, (unsigned int)node) )
    return 0;
  decayed = calls[k].value, opcode = calls[k].c >> 16, flags = calls[k].c & 0xffff, word = calls[k].d, ++k;
  if ( !record_is(calls, count, k, INV_DRIVER_ARITH_CODE, (unsigned int)first) || calls[k].b != decayed )
    return 0;
  code = (int)calls[k].value, first_word = calls[k].c & 0xffff, second_word = calls[k].d & 0xffff, ++k;
  zero_constant = opcode == 8 && !(flags & 8) && !word;
  null_constant = second_word >> 8 == 1 && (second_word & 0xf) == 1 && zero_constant;   /* (a void pointer 0) */
  if ( !code )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, (unsigned int)first) )
      return 0;
    if ( calls[k++].value )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, decayed) )
        return 0;
      if ( calls[k++].value )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_TYPES_ASSIGNABLE, (unsigned int)first) || calls[k].b != decayed || calls[k].c != 4 )
          return 0;
        if ( !calls[k++].value && !null_constant )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_DIAG_CONTEXT, (unsigned int)argument_index)
               || !record_is(calls, count, k + 1, INV_DRIVER_FORMAT12, (unsigned int)str_different_pointer_types_assignment)
               || calls[k + 1].b != calls[k].value )
            return 0;
          k += 2;
        }
        return converted(calls, count, k, decayed, 1, (unsigned int)first, first_word, (unsigned int)value);
      }
    }
    if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, (unsigned int)first) )
      return 0;
    if ( calls[k++].value )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, decayed) )
        return 0;
      if ( calls[k++].value )   /* (the cast warning: "%scasting to %s") */
      {
        if ( (k = described_warning(calls, count, k, (unsigned int)first, argument_index, INV_DRIVER_WARNING2, (unsigned int)str_casting_to_assignment)) < 0 )
          return 0;
        return converted(calls, count, k, decayed, 1, (unsigned int)first, first_word, (unsigned int)value);
      }
    }
    if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, (unsigned int)first) )
      return 0;
    enter = !calls[k++].value;
    if ( !enter )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, decayed) )
        return 0;
      enter = !calls[k++].value;
    }
    if ( enter )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_BASE_CODE, (unsigned int)first) )
        return 0;
      if ( calls[k++].value != 10 )
        return -1;   /* (incompatible type: report_error_with_text) */
      if ( !record_is(calls, count, k, INV_DRIVER_TYPES_ASSIGNABLE, (unsigned int)first) || calls[k].b != decayed || calls[k].c != 0 )
        return 0;
      if ( !calls[k++].value )
        return -1;   /* (convert_struct_value) */
      return k == count && value == (const void *)decayed;
    }
    if ( !zero_constant )   /* (the cast warning) */
      k = described_warning(calls, count, k, (unsigned int)first, argument_index, INV_DRIVER_WARNING2, (unsigned int)str_casting_to_assignment);
    else if ( warning_on(implicit_cast_warning_assignment) && argument_index )   /* (the implicit cast warning of an argument) */
      k = described_warning(calls, count, k, (unsigned int)first, argument_index, INV_DRIVER_FORMAT1B, (unsigned int)implicit_cast_warning_assignment);
    if ( k < 0 )
      return 0;
    return converted(calls, count, k, decayed, 1, (unsigned int)first, first_word, (unsigned int)value);
  }
  target_word = first_word;
  if ( argument_index )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_PROMOTION, (unsigned int)first) )
      return 0;
    target_word = calls[k++].value & 0xff;   /* (the promoted type: the code's byte and a 0) */
  }
  if ( warning_on(implicit_cast_warning_assignment) && argument_index )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_PROMOTION, (unsigned int)first) || !record_is(calls, count, k + 1, INV_DRIVER_PROMOTION, decayed) )
      return 0;
    k += 2;
    if ( ((calls[k - 1].value & 0xf) ^ (calls[k - 2].value & 0xff)) & 0xf )   /* (differing promotions: the implicit cast warning) */
      if ( (k = described_warning(calls, count, k, (unsigned int)first, argument_index, INV_DRIVER_FORMAT1B, (unsigned int)implicit_cast_warning_assignment)) < 0 )
        return 0;
  }
  if ( warning_on(truncation_warning_assignment) )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_INTEGER_KIND, (unsigned int)first) )
      return 0;
    target_kind = (int)(calls[k++].value & 0xf);
    if ( target_kind )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_INTEGER_KIND, decayed) )
        return 0;
      if ( (calls[k++].value & 0xf) == 5 )
      {
        if ( target_kind < 2 || target_kind > 5 )
          return -1;   /* (integer_ranks not set for the kind) */
        if ( target_kind < 5 )   /* (ranks 1..3 below 4) */
        {
          int narrowing = opcode != 8 || (flags & 8);
          if ( !narrowing )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_CONSTANT_FITS, word)
                 || calls[k].b != 8u * (unsigned int)ccm_type_widths_assignment[target_kind] )
              return 0;
            narrowing = !calls[k++].value;
          }
          if ( narrowing )   /* (the truncation warning: the argument's context, report_warning_with_text) */
          {
            if ( !record_is(calls, count, k, INV_DRIVER_DIAG_CONTEXT, (unsigned int)argument_index) )
              return 0;
            if ( !record_is(calls, count, k + 1, INV_DRIVER_WARNING1, (unsigned int)truncation_warning_assignment) || calls[k + 1].b != calls[k].value )
              return 0;
            k += 2;
          }
        }
      }
    }
  }
  return converted(calls, count, k, decayed, !argument_index, (unsigned int)first, target_word, (unsigned int)value);
}

/* An integer constant assigned to a pointer as the value of opt_freq's temporary in a data register (the leaf
   inv_repl_auto_temporaries marked INV_FLAG_TEMP_DATA) was the source's cast, not this conversion: the assignment
   converts an integer here through backend_convert_expression_type 00489c3c with address_conversion 0 (no flag 4: the
   folded constant takes the pointer's type and class), so alloc_expression 00403754 at 41-48 would give the cached
   constant an address register, not the code's data register; a cast's conversion (convert_for_address 00489c15) keeps
   the integer's class at +0x2c under flag 4: `p = (T *) c`.  The owner keeps its first occurrence's node
   (ccm_get_expression_owner 00462843 copies it), so a later store's spelling changes nothing (the recorded example's first
   use is an integer's); each such constant retyped as the destination's pointer with the cast flag 0x100 (the
   printer's explicit cast).  Traced: the original compiler trace analysis/
   phase12/traces/data-temp-constant-v1.txt (implicit_assign's temporary in A4, explicit_cast's in D6).  The count
   retyped.  O(nodes) */
int inv_convert_for_assignment_temporary_class(InvTree *t)
{
  int i, count = 0;
  if ( inv_rules_off("convert_for_assignment_temporary_class") )
    return 0;
  for ( i = 0; i < t->count; ++i )
  {
    InvTreeNode *n = &t->node[i], *v;
    const InvType *destination, *source;
    if ( n->opcode != OP_ASSIGN || n->left < 0 || n->right < 0 || (v = &t->node[n->right])->opcode != OP_CONST || !(v->flags & INV_FLAG_TEMP_DATA) )
      continue;
    destination = inv_inst_kind_type(t->node[n->left].kind), source = inv_inst_kind_type(v->kind);
    if ( destination && destination->derivation_count && source && !source->derivation_count )
      v->kind = t->node[n->left].kind, v->flags |= 0x100, ++count;
  }
  return count;
}
