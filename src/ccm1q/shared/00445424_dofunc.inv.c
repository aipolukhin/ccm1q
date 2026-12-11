/* Inverse of dofunc (00445424), from its code (the C dialect): a function definition
   compiled.  The unit's pending code flushed (reuse_entries_clear 1, genblk and
   init_generation of the unit block, reset_counter_once 1), the node pool marked
   (node_allocate), the interrupt flag taken (exchange_unit_flag 0); the declarator's type
   copied into the function type (copy_type_derivations 2), its descriptor
   (ccm_function_descriptor; none a template error), its parameters unmarked, the return
   type its base (ccm_header_base_step); an interrupt function with arguments or a value
   reported (report_format_0x12) and no longer one; section 0, the name saved
   (backend_save_operand_text), exported unless static (89: put_export_line), its label
   (put_function_label), section 0, the output begun (ccm1q_output_begin,
   reset_spill_records); the return type again, a class-19 type of no size made int
   (backend_type_class, sizeof_units), void (header_is_void) or plain int; not void: its
   result rule (backend_select_result_rule) and, returned in memory, the pointer's register
   (make_register_pointer_node, tmpreg, the frame pointer kept: 3, ccm_spill_all_temporaries);
   the first block (bb_beg, add_entry_action), the scopes (begin_function_scope,
   push_scope_same of the parameter state, enter_block_scope 0), the old-style parameter
   declarations (parse_parameter_declarations), the formals laid out
   (next_parameter_record to the terminator, class 115: copy_words8, allocate_member_offset
   mode 3 from frame_link_bytes + formal_area_bias, add_nop or for a negative offset
   add_param_convert), advance_counter, the name restored (ccm_restore_diagnostic_text); an
   earlier declaration (find_symbol_of_type 4: class 1, assignable with merging,
   types_assignable 0x40; its descriptor's prototype bit differing: the flags taken from
   it, else its count where it applies: ccm_set_descriptor_count; the "without prototype"
   warning unless it had one or the name is exempt), else the same warning for a non-static
   function; the count set (the argument bytes under a prototype), the function's symbol
   (ccm_create_internal_symbol 16, its type: copy_words8, ccm_install_internal_symbol);
   unnamed arguments a message; the body (push_scope_same, parse_body 16: compound_statement)
   and, falling off its end, the missing-return warnings (warning_enabled); advance_counter,
   leave_block_scope 0, the exit block (bb_beg) and the return label (place_new_label 17);
   the register shift allowed (opt_3d, no calls, no asm, not interrupt);
   clear_table_4b81d0, remove_tail_recursion, fold_branches 0 1, split_calls,
   fold_branches; find_objects, local_subexpressions; the lifetimes (analyze_flow), or
   without them (or with asm under opt_51) assign_indexed_action_indexes, find_scopes,
   refresh_loop_analysis, scrub_expressions, fold_expressions_all, copy_definition_ranges;
   the frame pointer mode (3 for a result in memory; elimination under opt_26 with a stack
   adjustment and the frame under 0x8000 bytes: 1 below 128, else 2; else 3) and, kept off
   3, the formals' offsets moved (next_parameter_record); find_scopes after the lifetimes,
   init_index_chunks, opt_freq, postflag_collapse, check_post_pre,
   backend_begin_saved_codegen_context, genblk of the first block; a result in memory copied
   (make_register_pointer_node, tmpreg, make_indirection twice, make_assignment 51, codexp);
   without errors and with opt_32 (not opt_5a) extend_lives and remove_lives; the formals'
   registers shifted (next_parameter_record, shift_record_registers for classes 97 and
   102); the function's symbols walked (a class-114 one's parameters skipped; 96, 97 and 102:
   the unused and unreachable warnings, frame_low_offset, shift_record_registers); the free
   registers shifted (shift_register); the frame (absorb_open_spills, the stack alignment),
   its two words (derivation_entry_count, set_derivation: the frame size, the registers with
   0x40000000 for no frame link), section 0, the epilogue (endfrm), the return label's line
   (put_stmt_label_line), check_output_stream, the trailer lines (opt_6b), the prologue
   (begin_frame), section 0, run_code_peepholer, init_generation of the first block, the
   pool freed to the mark (vfree).  The value: the function dump option before.  So the
   trace and the value are a member when the code run on them gives them
   (inv_dofunc_member: 1, or 0); the dialect, the listing note, phase timing, the dumps,
   static block functions (66) and the paths that end in a trap (the message reporters)
   are refused (-1); return_memory_without_value is a step (its address, the block).  The state the code reads mid-call is
   in the records at its read: the descriptor's flags (ccm_function_descriptor e, the
   function's own in out), the first formal's class (ccm_header_base_step e), the return
   type's word (header_is_void e), each parameter's class and name (next_parameter_record
   e, out), the earlier declaration's flags and class (find_symbol_of_type e, out), the
   name's exemption (warning_enabled e), the error count (genblk, codexp e), a local's
   flags and class (frame_low_offset e, out), the return label's number (endfrm out). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_df __asm__("DAT_004be690");
extern char listing_open_df __asm__("DAT_004a26b0");
extern char phase_timing_df __asm__("DAT_004be6a5");
extern char fold_dump_df __asm__("DAT_004be692");
extern signed char function_dump_df __asm__("DAT_004be69b");
extern int cxx_function_record_df __asm__("DAT_004bdc18");
extern char function_type_df __asm__("DAT_004bd6b0");
extern char return_type_df __asm__("DAT_004bd680");
extern char identifier_text_df __asm__("DAT_004be4e0");
extern char current_function_symbol_df __asm__("DAT_004bd6a8");
extern char interrupt_arguments_df[] __asm__("s_interrupt_function_'%s'_has_argu_004a6c2c");
extern char interrupt_value_df[] __asm__("s_interrupt_function_'%s'_has_non-_004a6c54");
extern int frame_link_bytes_df __asm__("DAT_004bc480");
extern int formal_area_bias_df __asm__("DAT_004bc784");
extern signed char warnings_df __asm__("DAT_004be659");
extern char without_prototype_df __asm__("DAT_004a1c00");
extern char definition_found_df[] __asm__("s_definition_004a6cac");
extern char definition_new_df[] __asm__("s_definition_004a6cc0");
extern char implicit_int_return_df __asm__("DAT_004a2130");
extern char missing_return_df __asm__("DAT_004a6b78");
extern char compound_statement_df __asm__("FUN_00411770");
extern char shift_option_df __asm__("DAT_004be67d");
extern char shift_allowed_df __asm__("DAT_004ac108");
extern char scope_lifetimes_df __asm__("DAT_004be670");
extern char asm_scope_off_df __asm__("DAT_004be691");
extern char frame_elimination_df __asm__("DAT_004be666");
extern unsigned int stack_adjustment_df __asm__("DAT_004bc78c");
extern int stack_alignment_df __asm__("DAT_004bc810");
extern unsigned int register_masks_df[24] __asm__("DAT_004bc490");
extern int frame_register_df __asm__("DAT_004bc7bc");
extern unsigned char register_count_df __asm__("DAT_004ac10c");
extern unsigned int reserved_registers_df __asm__("DAT_004bc47c");
extern unsigned int scratch_registers_df __asm__("DAT_004bc780");
extern unsigned int interrupt_saved_df __asm__("DAT_004bc788");
extern char extend_lives_option_df __asm__("DAT_004be672");
extern char no_extend_lives_df __asm__("DAT_004be69a");
extern char unreachable_option_df __asm__("DAT_004be669");
extern char unused_symbol_df[] __asm__("s_unused_symbol_'%s'_in_function_'_004a6ba0");
extern char unreachable_symbol_df[] __asm__("s_unreachable_symbol_'%s'_in_funct_004a6bc8");
extern char trailer_option_df __asm__("DAT_004be6ab");
extern char trailer_count_df __asm__("DAT_004be6ac");
extern int default_trailer_lines_df __asm__("DAT_004ae7d0");
extern void *node_pool_df __asm__("DAT_004a2b28");

typedef struct { const InvDriverCall *calls; int count, k; } DfState;

static const InvDriverCall *df_take(DfState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

/* the generic step record of a callee (its address in a) */
static const InvDriverCall *df_step(DfState *s, unsigned int address)
{
  return s->k < s->count && s->calls[s->k].kind == INV_DRIVER_FOLD_STEP && s->calls[s->k].a == address ? &s->calls[s->k++] : 0;
}

#define DF_TAKE(c, kind) do { if ( !((c) = df_take(s, (kind))) ) return 0; } while ( 0 )
#define DF_STEP(c, address) do { if ( !((c) = df_step(s, (address))) ) return 0; } while ( 0 )
#define DF_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define DF_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* ccm_set_descriptor_count's flags (004884d7, closed form): a count that cannot stand is
   reported (a trap here) */
static unsigned int df_set_count(unsigned int flags, int requested, int *reported)
{
  *reported = 0;
  if ( (flags & 2) == 0 || (flags & 0x1FFFC) != 0 )   /* (descriptor_count_applies) */
  {
    if ( flags & 2 )
    {
      *reported = (flags & 0x1FFFC) >> 2 != (unsigned int)requested;
      return flags;
    }
    return flags & 0xFFFE0003;
  }
  if ( requested && requested <= 0x7FFF )
    return ((unsigned int)(4 * requested) & 0x1FFFC) | (flags & 0xFFFE0003);
  return flags & ~2u & 0xFFFE0003;
}

/* a parameter walk from the descriptor: next_parameter_record to the terminator (class
   115), its records the formal walk's (records, n) */
static int df_walk(DfState *s, unsigned int cursor, const unsigned int *records, int n)
{
  const InvDriverCall *c;
  int k;
  for ( k = 0;; ++k )
  {
    DF_TAKE(c, INV_DRIVER_NEXT_PARAMETER);
    DF_NEED(c->a == cursor && k <= n && c->b == records[k]);
    if ( c->e == 115 )
      return k == n;
  }
}

int inv_dofunc_member(const void *declarator_type, int storage_class, unsigned int parse_body, int value, const InvDofuncState *state, const InvDriverCall *calls,
                      int count)
{
  DfState state_df = {calls, count, 0}, *s = &state_df;
  const InvDriverCall *c;
  unsigned int descriptor, flags = 0, previous_flags, first_block, exit_block, rule = 0, return_location = 0, mark, output, saved_name, parameter_state, cursor = 0, symbol = 0;
  unsigned int records[256], all_masks = 0, frame_mask, reserved, unsaved, frame_locals = 0, word, bits;
  int status, is_interrupt, returns_void, plain_int, in_memory = 0, frame_mode = 0, initial, area, argument_bytes, reported, shift, scope, errors, entries, k;
  int n, have_flags = 0, needs_frame_link, allocation;
  if ( dialect_df || listing_open_df || phase_timing_df || fold_dump_df || function_dump_df || cxx_function_record_df )
    return -1;   /* (the dialect, the listing note, phase timing, the dumps) */
  if ( value != function_dump_df )
    return 0;
  if ( storage_class == 77 )
    storage_class = 0;
  if ( storage_class == 66 )
    return -1;   /* (a static block function: its label from the current symbol) */
  if ( stack_alignment_df <= 0 || (stack_alignment_df & (stack_alignment_df - 1)) )
    return -1;   /* (the alignment loop's closed form is the power of two's) */
  DF_TAKE(c, INV_DRIVER_REUSE_CLEAR);
  DF_NEED(c->a == 1);
  DF_TAKE(c, INV_DRIVER_GENBLK);
  DF_NEED(c->a == state->unit_block);
  DF_TAKE(c, INV_DRIVER_INIT_GENERATION);
  DF_NEED(c->a == state->unit_block);
  DF_TAKE(c, INV_DRIVER_RESET_ONCE);
  DF_NEED(c->a == 1);
  DF_TAKE(c, INV_DRIVER_NODE_ALLOCATE);
  mark = c->out;
  DF_TAKE(c, INV_DRIVER_UNIT_STEP);
  DF_NEED(c->a == 0x454799 && c->b == 0);
  is_interrupt = (signed char)c->value;
  DF_TAKE(c, INV_DRIVER_COPY_DERIVATIONS);
  DF_NEED(c->a == (unsigned int)declarator_type && c->b == (unsigned int)&function_type_df && c->c == 2);
  DF_TAKE(c, INV_DRIVER_DESCRIPTOR);
  DF_NEED(c->a == (unsigned int)&function_type_df);
  if ( !(descriptor = c->value) )
    return -1;   /* (no descriptor: a template error) */
  DF_TAKE(c, INV_DRIVER_UNMARK);
  DF_NEED(c->a == (unsigned int)&function_type_df);
  DF_TAKE(c, INV_DRIVER_BASE_STEP);
  DF_NEED(c->a == (unsigned int)&function_type_df && c->b == (unsigned int)&return_type_df);
  if ( is_interrupt )
  {
    if ( c->e != 115 )   /* (arguments: the first formal not the terminator) */
    {
      DF_TAKE(c, INV_DRIVER_FORMAT12);
      DF_NEED(c->a == (unsigned int)interrupt_arguments_df && c->b == (unsigned int)&identifier_text_df);
      is_interrupt = 0;
    }
    DF_TAKE(c, INV_DRIVER_IS_VOID);
    DF_NEED(c->a == (unsigned int)&return_type_df);
    if ( !c->value )
    {
      DF_TAKE(c, INV_DRIVER_FORMAT12);
      DF_NEED(c->a == (unsigned int)interrupt_value_df && c->b == (unsigned int)&identifier_text_df);
      is_interrupt = 0;
    }
  }
  DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
  DF_NEED(c->a == 0);
  DF_TAKE(c, INV_DRIVER_SAVE_TEXT);
  DF_NEED(c->a == (unsigned int)&identifier_text_df);
  saved_name = c->value;
  if ( storage_class != 89 )
  {
    DF_TAKE(c, INV_DRIVER_PUT_EXPORT);
    DF_NEED(c->a == (unsigned int)&identifier_text_df);
  }
  DF_STEP(c, 0x41f1e9);   /* (put_function_label) */
  DF_NEED(c->b == (unsigned int)&identifier_text_df && c->c == (unsigned int)is_interrupt);
  DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
  DF_NEED(c->a == 0);
  DF_STEP(c, 0x418191);   /* (ccm1q_output_begin: the stream written) */
  output = c->value;
  DF_STEP(c, 0x481450);   /* (reset_spill_records) */
  DF_TAKE(c, INV_DRIVER_BASE_STEP);
  DF_NEED(c->a == (unsigned int)&function_type_df && c->b == (unsigned int)&return_type_df);
  DF_TAKE(c, INV_DRIVER_TYPE_CLASS);
  DF_NEED(c->a == (unsigned int)&return_type_df);
  if ( c->value == 19 )
  {
    DF_TAKE(c, INV_DRIVER_SIZEOF);
    DF_NEED(c->a == (unsigned int)&return_type_df);
  }
  DF_TAKE(c, INV_DRIVER_IS_VOID);
  DF_NEED(c->a == (unsigned int)&return_type_df);
  returns_void = c->value != 0;
  plain_int = !(c->e >> 8 & 0xFF) && (c->e & 0xEF) == 4;   /* (the return type's word: no derivations, int) */
  if ( !returns_void )
  {
    DF_TAKE(c, INV_DRIVER_TYPE_CLASS);
    DF_NEED(c->a == (unsigned int)&return_type_df);
    k = (int)c->value;
    DF_TAKE(c, INV_DRIVER_SELECT_RESULT);
    DF_NEED(c->a == (unsigned int)k && c->value);
    rule = c->value, in_memory = c->out != 0;
    if ( in_memory )
    {
      DF_STEP(c, 0x455588);   /* (make_register_pointer_node of the rule's register) */
      DF_NEED(c->b == ((const unsigned char *)rule)[6] && c->c == (unsigned int)&return_type_df);
      return_location = c->value;
      DF_TAKE(c, INV_DRIVER_TMPREG);
      DF_NEED(c->a == rule && c->b == 0);
      frame_mode = 3;
      DF_TAKE(c, INV_DRIVER_SPILL_ALL);
    }
  }
  DF_TAKE(c, INV_DRIVER_BB_BEG);
  first_block = c->value;
  DF_STEP(c, 0x407986);   /* (add_entry_action) */
  DF_NEED(c->b == first_block);
  DF_STEP(c, 0x40ab24);   /* (begin_function_scope) */
  DF_TAKE(c, INV_DRIVER_PUSH_SAME);
  parameter_state = c->a & 0xFFFF;
  DF_STEP(c, 0x40ab60);   /* (enter_block_scope) */
  DF_NEED(c->b == 0);
  DF_TAKE(c, INV_DRIVER_PARSE_PARAMETER_DECLARATIONS);
  /* the formals laid out */
  area = initial = frame_link_bytes_df + formal_area_bias_df;
  for ( k = 0;; ++k )
  {
    unsigned int header;
    DF_TAKE(c, INV_DRIVER_NEXT_PARAMETER);
    if ( !k )
      cursor = c->a;
    DF_NEED(c->a == cursor);
    if ( k >= (int)(sizeof(records) / sizeof(*records)) )
      return -1;
    records[k] = c->b;
    if ( c->e == 115 )
      break;
    DF_TAKE(c, INV_DRIVER_COPY8);
    DF_NEED(c->b == records[k] + 24);
    header = c->a;
    DF_TAKE(c, INV_DRIVER_ALLOCATE_OFFSET);
    DF_NEED(c->b == header && c->c == 3 && c->d == cursor && (int)c->e == area);
    area = (int)c->out;
    DF_STEP(c, (int)c->value >= 0 ? 0x409b70 : 0x40835e);   /* (add_nop, or add_param_convert) */
  }
  n = k;
  argument_bytes = area - initial;
  DF_TAKE(c, INV_DRIVER_ADVANCE_COUNTER);
  DF_TAKE(c, INV_DRIVER_RESTORE_TEXT);
  DF_NEED(c->a == (unsigned int)&identifier_text_df && c->b == saved_name);
  DF_TAKE(c, INV_DRIVER_FIND_SYMBOL_OF_TYPE);
  DF_NEED(c->a == 4 && c->b == (unsigned int)declarator_type);
  if ( c->value )   /* (an earlier declaration) */
  {
    unsigned int found = c->value, header, previous;
    if ( c->out != 1 )
      return -1;   /* (identifier redefined: the message) */
    DF_TAKE(c, INV_DRIVER_COPY8);
    DF_NEED(c->b == found + 24);
    header = c->a;
    DF_TAKE(c, INV_DRIVER_TYPES_ASSIGNABLE);
    DF_NEED(c->a == header && c->b == (unsigned int)&function_type_df && c->c == 0x40);
    if ( !c->value )
      return -1;   /* (type mismatch: the message) */
    DF_TAKE(c, INV_DRIVER_DESCRIPTOR);
    DF_NEED(c->a == header);
    if ( !(previous = c->value) )
      return -1;   /* (a template error) */
    previous_flags = c->e, flags = c->out, have_flags = 1;
    if ( ((flags & 2) ^ (previous_flags & 0xFF)) & 2 )
      flags = (flags & 0x80000001) | (previous_flags & 0x7FFFFFFE);
    else if ( (previous_flags & 2) == 0 || (previous_flags & 0x1FFFC) != 0 )   /* (descriptor_count_applies) */
    {
      DF_TAKE(c, INV_DRIVER_SET_COUNT);
      DF_NEED(c->a == descriptor && c->b == (previous_flags & 0x1FFFC) >> 2 && c->c == flags);
      flags = df_set_count(flags, (int)c->b, &reported);
      if ( reported )
        return -1;   /* (a count mismatch: the message) */
      DF_NEED(c->value == flags);
    }
    if ( previous == descriptor )
      previous_flags = flags;
    DF_TAKE(c, INV_DRIVER_WARNING_ENABLED);
    DF_NEED(c->a == (unsigned int)(int)warnings_df && c->b == (unsigned int)&without_prototype_df);
    if ( c->value && !(previous_flags & 1) && (c->e & 1) )
    {
      DF_TAKE(c, INV_DRIVER_FORMAT1B);
      DF_NEED(c->a == (unsigned int)&without_prototype_df && c->b == (unsigned int)&identifier_text_df && c->c == (unsigned int)definition_found_df);
    }
    if ( previous_flags & 1 )
      flags |= 1;
  }
  else if ( storage_class != 89 )
  {
    DF_TAKE(c, INV_DRIVER_WARNING_ENABLED);
    DF_NEED(c->a == (unsigned int)(int)warnings_df && c->b == (unsigned int)&without_prototype_df);
    if ( c->value && (c->e & 2) )
    {
      DF_TAKE(c, INV_DRIVER_FORMAT1B);
      DF_NEED(c->a == (unsigned int)&without_prototype_df && c->b == (unsigned int)&identifier_text_df && c->c == (unsigned int)definition_new_df);
    }
  }
  DF_TAKE(c, INV_DRIVER_SET_COUNT);
  DF_NEED(c->a == descriptor && (!have_flags || c->c == flags));
  flags = c->c;
  if ( !(flags & 2) )
    argument_bytes = 0;
  DF_NEED(c->b == (unsigned int)argument_bytes);
  flags = df_set_count(flags, argument_bytes, &reported);
  if ( reported )
    return -1;
  DF_NEED(c->value == flags);
  if ( !(flags & 2) )
    argument_bytes = 0;
  DF_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  DF_NEED(c->a == (unsigned int)&current_function_symbol_df && c->b == (unsigned int)&identifier_text_df && c->c == 16 && c->d == 1);
  symbol = c->value;
  DF_TAKE(c, INV_DRIVER_COPY8);
  DF_NEED(c->a == symbol + 24 && c->b == (unsigned int)&function_type_df);
  DF_TAKE(c, INV_DRIVER_INSTALL);
  DF_NEED(c->a == symbol && (c->b & 0xFFFF) == parameter_state);
  /* the arguments named */
  for ( k = 0;; ++k )
  {
    DF_TAKE(c, INV_DRIVER_NEXT_PARAMETER);
    DF_NEED(c->a == cursor && k <= n && c->b == records[k]);
    if ( c->e == 115 )
      break;
    if ( !(c->out & 0xFF) )
      return -1;   /* (an argument without a name: the message) */
  }
  DF_NEED(k == n);
  DF_TAKE(c, INV_DRIVER_PUSH_SAME);
  DF_NEED((c->a & 0xFFFF) == parameter_state);
  if ( parse_body != (unsigned int)&compound_statement_df )
    return -1;
  DF_TAKE(c, INV_DRIVER_COMPOUND_STATEMENT);
  DF_NEED(c->a == 16);
  if ( !(c->value & 0x40) )   /* (the end of the body reached) */
  {
    if ( !returns_void )
    {
      int warned = 0;
      if ( plain_int )
      {
        DF_TAKE(c, INV_DRIVER_WARNING_ENABLED);
        DF_NEED(c->a == (unsigned int)(int)warnings_df && c->b == (unsigned int)&implicit_int_return_df);
        if ( (warned = c->value != 0) )   /* (the implicit int return warning with the function's name) */
        {
          DF_TAKE(c, INV_DRIVER_WARNING1);
          DF_NEED(c->a == (unsigned int)&implicit_int_return_df && c->b == symbol + 48);
        }
      }
      if ( !warned )
      {
        DF_TAKE(c, INV_DRIVER_WARNING_ENABLED);
        DF_NEED(c->a == (unsigned int)(int)warnings_df && c->b == (unsigned int)&missing_return_df);
        if ( c->value )   /* (the missing return warning with the function's name) */
        {
          DF_TAKE(c, INV_DRIVER_WARNING1);
          DF_NEED(c->a == (unsigned int)&missing_return_df && c->b == symbol + 48);
        }
      }
    }
    if ( in_memory )   /* (return_memory_without_value of the current block) */
    {
      DF_STEP(c, 0x409352);
      DF_NEED(c->value == c->b);
    }
  }
  DF_TAKE(c, INV_DRIVER_ADVANCE_COUNTER);
  DF_STEP(c, 0x40ac04);   /* (leave_block_scope) */
  DF_NEED(c->b == 0);
  DF_TAKE(c, INV_DRIVER_BB_BEG);
  exit_block = c->value;
  DF_STEP(c, 0x454de0);   /* (place_new_label: the return label) */
  DF_NEED(c->b == 17);
  shift = shift_option_df && shift_allowed_df && !state->function_call_count && !state->has_inline_asm && !is_interrupt;
  DF_STEP(c, 0x43d0ae);   /* (clear_table_4b81d0) */
  DF_TAKE(c, INV_DRIVER_TAIL_RECURSION);
  DF_NEED(c->a == first_block && c->b == exit_block);
  DF_TAKE(c, INV_DRIVER_FOLD_BRANCHES);
  DF_NEED(c->a == first_block && c->b == 0 && c->c == 1);
  DF_STEP(c, 0x459663);   /* (split_calls) */
  DF_NEED(c->b == first_block);
  DF_TAKE(c, INV_DRIVER_FOLD_BRANCHES);
  DF_NEED(c->a == first_block && c->b == 0 && c->c == 1);
  DF_STEP(c, 0x4635f9);   /* (find_objects) */
  DF_NEED(c->b == first_block);
  DF_STEP(c, 0x475cc0);   /* (local_subexpressions) */
  DF_NEED(c->b == first_block);
  scope = scope_lifetimes_df && !(asm_scope_off_df && state->has_inline_asm);
  if ( scope )
  {
    DF_TAKE(c, INV_DRIVER_ANALYZE_FLOW);
    DF_NEED(c->a == first_block);
  }
  else
  {
    DF_STEP(c, 0x449a51);   /* (assign_indexed_action_indexes) */
    DF_NEED(c->b == first_block);
    DF_STEP(c, 0x46fb40);   /* (find_scopes) */
    DF_NEED(c->b == first_block);
    DF_STEP(c, 0x46157c);   /* (refresh_loop_analysis) */
    DF_NEED(c->b == first_block);
    DF_STEP(c, 0x468dff);   /* (scrub_expressions) */
    DF_NEED(c->b == first_block);
    DF_TAKE(c, INV_DRIVER_FOLD_EXPRESSIONS_ALL);
    DF_NEED(c->a == first_block && c->b == 0);
    DF_STEP(c, 0x4614d0);   /* (copy_definition_ranges) */
    DF_NEED(c->b == first_block);
  }
  /* the frame pointer mode */
  if ( !frame_mode )
  {
    int bytes = area + state->frame_temporary_bytes + stack_alignment_df + state->frame_object_bytes;
    frame_mode = frame_elimination_df && stack_adjustment_df && bytes < 0x8000 ? (bytes < 128 ? 1 : 2) : 3;
  }
  frame_mask = frame_mode != 3 ? register_masks_df[frame_register_df] : 0;
  reserved = reserved_registers_df & ~frame_mask;
  if ( frame_mode != 3 )   /* (the formals' offsets moved) */
    DF_RUN(df_walk(s, cursor, records, n));
  if ( scope )
  {
    DF_STEP(c, 0x46fb40);   /* (find_scopes) */
    DF_NEED(c->b == first_block);
  }
  DF_STEP(c, 0x406440);   /* (init_index_chunks: the statements, the registers taken, the frame) */
  DF_NEED(!(c->c & frame_mask));
  DF_TAKE(c, INV_DRIVER_OPT_FREQ);
  DF_NEED(c->a == first_block);
  DF_STEP(c, 0x469bed);   /* (postflag_collapse) */
  DF_NEED(c->b == first_block);
  DF_STEP(c, 0x469946);   /* (check_post_pre) */
  DF_TAKE(c, INV_DRIVER_BEGIN_SAVED);
  DF_TAKE(c, INV_DRIVER_GENBLK);
  DF_NEED(c->a == first_block);
  errors = (int)c->e;
  if ( in_memory )   /* (the result copied to its place) */
  {
    unsigned int pointer, source, destination;
    DF_STEP(c, 0x455588);
    DF_NEED(c->b == ((const unsigned char *)rule)[6] && c->c == (unsigned int)&return_type_df);
    pointer = c->value;
    DF_TAKE(c, INV_DRIVER_TMPREG);
    DF_NEED(c->a == rule && c->b == 0);
    DF_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
    DF_NEED(c->a == pointer);
    source = c->value;
    DF_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
    DF_NEED(c->a == return_location);
    destination = c->value;
    DF_TAKE(c, INV_DRIVER_MAKE_ASSIGNMENT);
    DF_NEED(c->a == 51 && c->b == destination && c->c == source);
    k = (int)c->value;
    DF_TAKE(c, INV_DRIVER_CODEXP);
    DF_NEED(c->a == 0 && c->b == (unsigned int)k);
    errors = (int)c->e;
  }
  if ( !errors && scope_lifetimes_df && extend_lives_option_df && !no_extend_lives_df )
  {
    DF_STEP(c, 0x451c6a);   /* (extend_lives) */
    DF_STEP(c, 0x45312d);   /* (remove_lives) */
  }
  /* the formals' registers shifted */
  for ( k = 0;; ++k )
  {
    DF_TAKE(c, INV_DRIVER_NEXT_PARAMETER);
    DF_NEED(c->a == cursor && k <= n && c->b == records[k]);
    if ( c->e == 115 )
      break;
    if ( shift && (c->e == 97 || c->e == 102) )
    {
      unsigned int record = c->b;
      DF_STEP(c, 0x4477a3);   /* (shift_record_registers) */
      DF_NEED(c->b == record);
    }
  }
  DF_NEED(k == n);
  /* the function's symbols walked */
  while ( s->k < s->count )
  {
    const InvDriverCall *t = &s->calls[s->k];
    if ( t->kind == INV_DRIVER_NEXT_PARAMETER )   /* (a class-114 symbol's parameters skipped) */
    {
      do
      {
        DF_TAKE(c, INV_DRIVER_NEXT_PARAMETER);
        DF_NEED(c->a == cursor);
      }
      while ( c->e != 115 );
    }
    else if ( t->kind == INV_DRIVER_WARNING_ENABLED && t->b == (unsigned int)unused_symbol_df )
    {
      const InvDriverCall *unused, *unreachable = 0, *unused_report, *unreachable_report = 0;
      DF_TAKE(unused, INV_DRIVER_WARNING_ENABLED);
      DF_NEED(unused->a == (unsigned int)(int)warnings_df);
      unused_report = df_take(s, INV_DRIVER_FORMAT1B);
      if ( unreachable_option_df )
      {
        DF_TAKE(unreachable, INV_DRIVER_WARNING_ENABLED);
        DF_NEED(unreachable->a == (unsigned int)(int)warnings_df && unreachable->b == (unsigned int)unreachable_symbol_df);
        unreachable_report = df_take(s, INV_DRIVER_FORMAT1B);
      }
      DF_STEP(c, 0x44762b);   /* (frame_low_offset: the local's flags in e, its class in out) */
      DF_NEED(c->c == frame_locals && (c->out == 96 || c->out == 97 || c->out == 102));
      DF_NEED(!unused_report == !(unused->value && !(c->e & 0x40000A)));
      DF_NEED(!unused_report || (unused_report->a == (unsigned int)unused_symbol_df && unused_report->b == c->b + 48 && unused_report->c == symbol + 48));
      if ( unreachable )
      {
        DF_NEED(!unreachable_report == !(unreachable->value && (c->e & 2) && !(c->e & 0xC00000)));
        DF_NEED(!unreachable_report
                || (unreachable_report->a == (unsigned int)unreachable_symbol_df && unreachable_report->b == c->b + 48 && unreachable_report->c == symbol + 48));
      }
      frame_locals = c->value;
      if ( shift && (c->out == 97 || c->out == 102) )
      {
        unsigned int local = c->b;
        DF_STEP(c, 0x4477a3);
        DF_NEED(c->b == local);
      }
    }
    else
      break;
  }
  /* the free registers shifted, in order */
  for ( k = -1; (c = df_take(s, INV_DRIVER_SHIFT)); k = (int)c->a )
    DF_NEED(shift && (int)c->a > k && (int)c->a < register_count_df && !(register_masks_df[c->a] & reserved));
  /* the frame */
  DF_STEP(c, 0x481783);   /* (absorb_open_spills) */
  DF_NEED(c->c == frame_locals);
  allocation = (int)c->value;
  if ( (k = -allocation & (stack_alignment_df - 1)) )
    allocation -= stack_alignment_df - k;
  needs_frame_link = !frame_elimination_df || (frame_mode == 3 && (area != initial || allocation));
  DF_TAKE(c, INV_DRIVER_ENTRY_COUNT);
  DF_NEED(c->a == (unsigned int)&function_type_df);
  entries = (int)c->value;
  DF_TAKE(c, INV_DRIVER_SET_DERIVATION);
  DF_NEED(c->a == (unsigned int)&function_type_df && c->b == (unsigned int)entries && c->c == 0 && c->d == (unsigned int)-allocation);
  DF_TAKE(c, INV_DRIVER_ENTRY_COUNT);
  DF_NEED(c->a == (unsigned int)&function_type_df);
  entries = (int)c->value;
  DF_TAKE(c, INV_DRIVER_SET_DERIVATION);
  DF_NEED(c->a == (unsigned int)&function_type_df && c->b == (unsigned int)entries + 1 && c->c == 0);
  unsaved = is_interrupt ? scratch_registers_df & ~interrupt_saved_df : scratch_registers_df;
  for ( k = 0; k < 24; ++k )
    all_masks |= register_masks_df[k];
  word = c->d, bits = word & ~0x40000000u;
  DF_NEED(!(bits & ~all_masks) && !(bits & (unsaved | reserved)));   /* (the registers taken, none unsaved or reserved) */
  DF_NEED((all_masks & 0x40000000) || !(word & 0x40000000) == needs_frame_link);
  DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
  DF_NEED(c->a == 0);
  DF_STEP(c, 0x41f9d5);   /* (endfrm: the return register in e, the return label's number after in out) */
  DF_NEED(c->b == (unsigned int)needs_frame_link && c->c == (unsigned int)is_interrupt && c->d == (unsigned int)argument_bytes
          && c->e == (returns_void || in_memory ? 0xFFFFFFFFu : ((const unsigned char *)rule)[6]));
  if ( (word = c->out) )
  {
    DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
    DF_NEED(c->a == 0);
    DF_TAKE(c, INV_DRIVER_PUT_STMT_LABEL);
    DF_NEED(c->a == word + 1);
  }
  DF_TAKE(c, INV_DRIVER_CHECK_OUTPUT);
  DF_NEED(c->a == output);
  if ( trailer_option_df )
  {
    DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
    DF_NEED(c->a == 0);
    DF_TAKE(c, INV_DRIVER_CHECK_OUTPUT);
    DF_NEED(c->a == output);
  }
  DF_STEP(c, 0x41f55c);   /* (begin_frame) */
  DF_NEED(c->b == (unsigned int)needs_frame_link);
  DF_TAKE(c, INV_DRIVER_SELECT_SECTION);
  DF_NEED(c->a == 0);
  DF_STEP(c, 0x4181d6);   /* (run_code_peepholer) */
  DF_TAKE(c, INV_DRIVER_INIT_GENERATION);
  DF_NEED(c->a == first_block);
  DF_TAKE(c, INV_DRIVER_VFREE);
  DF_NEED(c->a == (unsigned int)node_pool_df && c->b == mark);
  (void)default_trailer_lines_df, (void)trailer_count_df;
  return s->k == s->count;
}

/* The generating direction (the decompiler, Phase 12 task 12): the frame pointer elimination mode the decompiled function
   compiles with.  dofunc at 748-767: frame_mode_bytes = formal_area_end + frame_temporary_bytes (every declared local's
   aligned size, 004bd694: block-scoped locals overlap in the frame but each counts) + stack_alignment + frame_object_bytes
   (find_objects 004635f9: at least 32); 1 below 128, 2 below 0x8000 (the matcher's 8-bit indexed selectors only in 1:
   `CLR.B %-_998-0x29(A7,D7.L)` there, `LEA %-_998-0x29(A7),A0 / CLR.B 0(A0,D7.L)` in 2).  SDS debug records gives the frame's
   allocation (the context's mode by its size); the skeleton the core runs in (the same declarations and parameters, its
   body's objects the least, 32) computed the same sum: its mode 2 is the function's too (the recorded example: an 82-byte frame,
   its 23 locals' sum over 128; traced: the original compiler trace analysis/phase12/traces/
   declared-frame-mode-v1.txt; switch dofunc_declared_frame_mode).  O(1) */
int inv_dofunc_frame_mode(int context_mode, int skeleton_mode)
{
  if ( context_mode == 1 && skeleton_mode == 2 && !inv_rules_off("dofunc_declared_frame_mode") )
    return 2;
  return context_mode;
}

/* dofunc 00445424 with a value returned in memory (return_in_memory, backend_select_result_rule): at 405-411 the
   result rule's pointer register (its aux) is the return location (make_register_pointer_node), claimed (tmpreg) and
   spilled to the frame by ccm_spill_all_temporaries -- the body's first line `MOVE.L A<r>,<frame slot>`; at 829-836,
   after the body, codexp(ASSIGN(IND(the return location), IND(the pointer register))) copies the value the return left
   the register pointing to into the caller's place: the spilled location reloaded into A0 (`MOVE.L <slot>,A0`), then
   the type's parts through (A<r>) into (A0) (inst's MOVE rules, one line a part).  Neither is a C statement: the
   declared return type gives both (traced: the original compiler trace analysis/phase12/traces/
   return-memory-v1.txt; the recorded example's float).  inv_dofunc_return_memory_spill: 1 when `line` is the spill of
   register r (8..15), the slot's text into slot.  O(line length) */
int inv_dofunc_return_memory_spill(const char *line, int r, char *slot, int size)
{
  char text[16];
  const char *at;
  if ( r < 8 || r > 15 || inv_rules_off("dofunc_return_memory") )
    return 0;
  snprintf(text, sizeof(text), "\tMOVE.L\tA%d,", r - 8);
  if ( strncmp(line, text, strlen(text)) )
    return 0;
  at = line + strlen(text);
  if ( !(at[0] == '%' || (at[0] == '-' && strstr(at, "(A6)"))) )
    return 0;   /* (a frame slot: the frame pointer's or the stack's) */
  snprintf(slot, (unsigned int)size, "%.*s", (int)strcspn(at, "\n"), at);
  return 1;
}
/* (whether the function being compiled returns its value in memory: dofunc's return_in_memory, 004bd68c) */
extern int return_in_memory_dofunc __asm__("DAT_004bd68c");
int inv_dofunc_return_memory(void)
{
  return return_in_memory_dofunc;
}
/* the epilogue's copy (dofunc at 829-836, above): lines[0..n) the slot's reload into A0 and one MOVE a part from
   d(A<r>) to d(A0); 1 when so.  O(n x line length) */
int inv_dofunc_return_memory_copy(const char *const *lines, int n, int r, const char *slot)
{
  char text[96], from[16], to[16];
  int k, parts = 0;
  if ( n < 2 || r < 8 || r > 15 || inv_rules_off("dofunc_return_memory") )
    return 0;
  snprintf(text, sizeof(text), "\tMOVE.L\t%s,A0", slot);
  if ( strncmp(lines[0], text, strlen(text)) || (lines[0][strlen(text)] && lines[0][strlen(text)] != '\n') )
    return 0;
  snprintf(from, sizeof(from), "(A%d),", r - 8), snprintf(to, sizeof(to), "(A0)");
  for ( k = 1; k < n; ++k )
  {
    const char *l = lines[k], *f, *g;
    if ( strncmp(l, "\tMOVE.", 6) || !l[6] || !strchr("BWL", l[6]) || l[7] != '\t' || !(f = strstr(l + 8, from)) || !(g = strstr(f + strlen(from), to)) )
      return 0;
    ++parts;
  }
  return parts > 0;
}
