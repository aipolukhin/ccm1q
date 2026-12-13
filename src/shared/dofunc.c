/* The function descriptor at +0x08 receives bit 20 when the current function symbol receives the
 * same bit. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "address_increments.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int allocation_size;
extern int registers_taken;
extern int current_function_symbol;
extern int return_label;
extern int reserved_registers;
extern char frame_pointer_mode;
extern int tail_merged_flag;
extern int stack_directive_emitted;
extern int ccm_adjusted_negative_constant;
extern char temporaries_closed;
extern SdsTypeHeader return_type;
extern unsigned int *function_block_scope;
extern int return_location;
extern void __cdecl reuse_entries_clear(int);
extern int __cdecl genblk(SdsBasicBlock *first_block);
extern SdsBasicBlock *unit_block;
extern void __cdecl init_generation(struct SdsBasicBlock *);
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);
extern char has_inline_asm;
extern int function_call_count;
extern char shift_registers;
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int __cdecl exchange_unit_flag(char);
extern unsigned int scratch_registers_used;
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern SdsTypeHeader function_type;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_dofunc_no_barg[];
extern unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_interrupt_function_has_argu[];
extern char identifier_text;
extern char str_interrupt_function_has_non[];
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern int __cdecl select_section(int);
extern char *__cdecl backend_save_operand_text(char *Source);
extern unsigned char *__cdecl gensym(unsigned int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int ccm_new_internal_name_id();
extern int __cdecl put_export_line(char *Buffer);
extern char current_storage_class;
extern int cxx_function_record;
extern int __cdecl put_function_label(char *Buffer, int);
extern FILE *ccm1q_output_begin();
extern int reset_spill_records();
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern char returns_plain_int;
extern char returns_void;
extern int return_in_memory;
extern SdsInstructionRuleView *return_rule;
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern SdsExpression *__cdecl make_register_pointer_node(unsigned int register_id, SdsTypeHeader *source);
extern int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern SdsTypeHeader *codegen_expression_root;
extern void ccm_spill_all_temporaries();
extern int bb_beg();
extern int __cdecl add_entry_action(unsigned int *);
extern int label_list;
extern int begin_function_scope();
extern short __cdecl push_scope_same(short);
extern unsigned int *__cdecl enter_block_scope(int);
extern int parse_parameter_declarations();
extern int frame_link_bytes;
extern int formal_area_bias;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int current_block_scope;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern SdsAction *add_nop();
extern SdsAction *add_param_convert();
extern void advance_counter();
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_inconsistent_linkage_for[];
extern int __cdecl cxx_linkage_differs(SdsSymbol *);
extern int __cdecl put_internal_label(unsigned int);
extern int __cdecl put_label(char *Buffer);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char str_equ[];
extern FILE *asm_output;
extern int __cdecl put_internal_label_line(unsigned int);
extern char str_dofunc_no_barg2[];
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern int __cdecl descriptor_count_applies(unsigned int flags_and_parameter_count);
extern int __cdecl report_format2_0x1b(char *Format, int, int);
extern char str_without_prototype;
extern char str_definition_2[];
extern int warning_enabled(int, char *, ...);
extern int cxx_class_depth[];
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char prototype_exempt_name[];
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *, SdsTypeHeader *);
extern char str_type_mismatch_on[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_identifier_redefined[];
extern char str_definition_4[];
extern char prototype_exempt_name_2[];
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_function_definition_not_same_as_d[];
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *, SdsTypeHeader *, int, int);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int token_position;
extern char labels_used;
extern int __cdecl ccm_install_internal_symbol(int, int);
extern int diagnostic_function_symbol;
extern unsigned int __cdecl diagnostic_context_text(int);
extern char str_argument_names_required_in_fu[];
extern char str_dofunc_lsdtlist[];
extern int cxx_local_static_dtors;
extern SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head);
extern int cxx_static_objects;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern int cxx_static_initializers;
extern int frame_temporary_bytes;
extern int frame_object_bytes;
extern long __cdecl phase_begin(const char *format, const char *name);
extern char str_parsing_function[];
extern void cxx_member_initializers(void);
extern int peek_token();
extern void cxx_finish_destructor_body(void);
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl bb_eret(SdsExpression *);
extern int __cdecl report_message_0x12(char *Source);
extern char str_no_return_value_at_closing_brace[];
extern int __cdecl report_warning_with_text(char *Format, int);
extern char implicit_int_return_warning;
extern char missing_return_warning;
extern unsigned int __cdecl return_memory_without_value(int);
extern int current_block;
extern void __cdecl leave_block_scope(int);
extern unsigned int __cdecl place_new_label(int);
extern char str_goto_label_was_not_defined[];
extern int __cdecl define_label_here(int, int);
extern char shift_registers_allowed;
extern int phase_end(void);
extern int clear_expression_identity_buckets();
extern char str_branch_folding[];
extern unsigned int __cdecl dump_blocks(SdsBasicBlock *);
extern int *__cdecl remove_tail_recursion(int *, int);
extern int __cdecl fold_branches(unsigned int *, int, int);
extern int __cdecl split_calls(int *j);
extern int lib_printf(const char *const Format, ...);
extern char str_function[];
extern char str_finding_objects[];
extern int __cdecl find_objects(unsigned int *);
extern char str_local_subexpressions[];
extern int __cdecl local_subexpressions(SdsBasicBlock *first_block);
extern char str_lifetime_analysis[];
extern int __cdecl analyze_flow(void *first_block);
extern int __cdecl assign_indexed_action_indexes(void *first_block);
extern int dump_definition_records(void);
extern unsigned int __cdecl dump_scope_lives(SdsBasicBlock *);
extern unsigned int __cdecl dump_scope_blocks(SdsBasicBlock *);
extern unsigned int *__cdecl find_scopes(unsigned int *);
extern int __cdecl refresh_loop_analysis(void *source_context);
extern char str_scrubbing_expressions[];
extern int __cdecl scrub_expressions(SdsBasicBlock *first_block);
extern int __cdecl fold_expressions_all(int *, int, unsigned int *);
extern unsigned int __cdecl copy_definition_ranges(SdsBasicBlock *);
extern char str_early_code_forced_a_frame_p[];
extern char str_trying_frame_pointer_elimin[];
extern char str_frame_pointer_elimination_n[];
extern unsigned int ccm_internal_stack_adjustment;
extern int stack_alignment;
extern unsigned int register_masks[24];
extern int frame_register;
extern SdsSourceScopeOwner *scope_owner_list;
extern char str_allocating_resources[];
extern int __cdecl init_index_chunks(unsigned int, int, int);
extern unsigned int statement_count;
extern void __cdecl opt_freq(void *phase_graph);
extern char str_scrubbing_expressions_ii[];
extern int __cdecl postflag_collapse(int *);
extern char str_scrubbing_expressions_iii[];
extern int check_post_pre();
extern char str_generating_code[];
extern void __cdecl backend_begin_saved_codegen_context();
extern char str_dofunc_dirty_stack[];
extern int emitted_stack_pop_bytes;
extern int requested_stack_pop_bytes;
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern void __cdecl codexp(SdsInstructionRule *, SdsTypeHeader *);
extern char str_extending_lives[];
extern int extend_lives();
extern char str_removing_lives[];
extern SdsSourceScopeOwner *remove_lives();
extern int error_count;
extern char str_shifting_registers[];
extern int register_shift_map[24];
extern char register_count;
extern int __cdecl shift_record_registers(SdsSymbol *record);
extern char str_unused_symbol_in_function[];
extern char str_unreachable_symbol_in_funct[];
extern int *__cdecl frame_low_offset(int **, signed int);
extern int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *);
extern int __cdecl shift_register(int);
extern int __cdecl absorb_open_spills(int, int stack_offset);
extern int __cdecl derivation_entry_count(SdsTypeHeader *type_header);
extern int __cdecl set_derivation(int, int, int, int);
extern unsigned int scratch_registers;
extern int interrupt_saved_registers;
extern int __cdecl endfrm(int, int, int, int);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern int __cdecl put_stmt_label_line(unsigned int);
extern int __cdecl check_output_stream(int);
extern int default_trailer_lines;
extern char *trailer_line_text;
extern int current_section;
extern FILE *final_output;
extern int __cdecl begin_frame(int);
extern char str_code_peepholer[];
extern int run_code_peepholer();
extern int __cdecl vfree(char *, unsigned int);
extern void *node_pool;
extern void cxx_emit_local_static_dtors(void);
char __cdecl dofunc(SdsTypeHeader *declarator_type, int storage_class, int (__cdecl *parse_body)(int));

char __cdecl dofunc(SdsTypeHeader *declarator_type, int storage_class, int (__cdecl *parse_body)(int))
{
  const char *static_label_text;
  const char *linkage_label_text;
  int return_type_class;
  unsigned int previous_argument_count;
  int argument_context_text;
  int constructed_object;
  SdsExpression *constructed_object_node;
  SdsExpression *constructed_object_value;
  int constructed_type_class;
  SdsExpression *return_destination;
  SdsExpression *return_copy;
  int frame_entry_index;
  int registers_entry_index;
  SdsExpression *return_source;
  int negative_frame_size;
  int registers_word;
  const char *warning_argument_1;
  const char *warning_argument_2;
  unsigned int unsaved_registers;
  int trailer_lines;
  int trailer_line;
  SdsSourceScopeOwner *scope_owner;
  int frame_mode_bytes;
  int fold_changes;
  char saved_scope_lifetimes;
  int warned_function_symbol;
  int cxx_static_record;
  int cxx_static_object;
  int cxx_entry_index;
  int cxx_static_chunk;
  unsigned int previous_flags;
  unsigned char *formal_records;
  char *saved_name;
  int argument_bytes;
  int *frame_locals;
  unsigned int linkage_symbol;
  char saved_frame_pointer_mode;
  int saved_bd604;
  char is_interrupt;
  int saved_frame_size;
  int saved_registers_taken;
  int saved_reserved_registers;
  int saved_function_dump;
  SdsFunctionDescriptor *previous_descriptor;
  SdsExpression *memory_mark;
  int saved_return_location;
  unsigned char register_index;
  int saved_return_label;
  SdsTypeHeader type_header;
  SdsFunctionDescriptor *function_descriptor;
  SdsBasicBlock *first_block;
  int argument_index;
  unsigned char saved_return_type[20];
  int saved_function_symbol;
  SdsSymbol *current_record;
  int exit_block;
  int saved_be874;
  int formal_area_end;
  SdsExpression *return_pointer_node;
  int needs_frame_link;
  SdsSymbol *cursor;
  int formal_offset;
  int label;
  unsigned int *saved_be880;
  int scopes_found_early;

  linkage_symbol = 0;
  saved_function_dump = compiler_options.dump_function_passes;
  saved_frame_size = allocation_size;
  saved_registers_taken = registers_taken;
  saved_function_symbol = current_function_symbol;
  saved_return_label = return_label;
  saved_reserved_registers = reserved_registers;
  saved_frame_pointer_mode = frame_pointer_mode;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  ccm_adjusted_negative_constant = 0;
  temporaries_closed = 0;
  return_label = 0;
  registers_taken = reserved_registers;
  allocation_size = 0;
  frame_pointer_mode = 0;
  ccm_copy_bytes_forward(saved_return_type, &return_type, sizeof(saved_return_type));
  saved_be880 = function_block_scope;
  saved_return_location = return_location;
  reuse_entries_clear(1);
  genblk(unit_block);
  init_generation(unit_block);
  reset_counter_once(1);
  has_inline_asm = 0;
  function_call_count = 0;
  shift_registers = 0;
  node_allocate(&memory_mark);
  is_interrupt = exchange_unit_flag(0);
  scratch_registers_used = 0;
  if ( storage_class == 77 )
    storage_class = 0;
  copy_type_derivations(declarator_type, (int)&function_type, 2);
  function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_dofunc_no_barg);
  unmark_parameters(&function_type);
  ccm_header_base_step(&function_type, &return_type);
  if ( is_interrupt )
  {
    formal_records = function_descriptor->formal_records;
    if ( !formal_records || formal_records[20] != 115 )
    {
      report_format_0x12(str_interrupt_function_has_argu, (int)&identifier_text);
      is_interrupt = 0;
    }
    if ( !header_is_void(&return_type) )
    {
      report_format_0x12(str_interrupt_function_has_non, (int)&identifier_text);
      is_interrupt = 0;
    }
  }
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  select_section(0);
  saved_name = backend_save_operand_text(&identifier_text);
  if ( storage_class == 66 )
  {
    static_label_text = gensym(*(unsigned int *)(current_function_symbol + 12));
    lib_strcpy(&identifier_text, static_label_text);
  }
  else if ( compiler_options.dialect && (current_storage_class || cxx_function_record) )
  {
    cursor = find_symbol_of_type(4u, declarator_type);
    if ( cursor && types_assignable(declarator_type, &cursor->type_header.kind_qualifiers, 1) )
      linkage_symbol = *nominal_record_label_slot(cursor);
    if ( !linkage_symbol )
      linkage_symbol = ccm_new_internal_name_id();
    linkage_label_text = gensym(linkage_symbol);
    lib_strcpy(&identifier_text, linkage_label_text);
  }
  else if ( storage_class != 89 )
  {
    put_export_line(&identifier_text);
  }
  put_function_label(&identifier_text, is_interrupt);
  select_section(0);
  ccm1q_output_begin();
  reset_spill_records();
  ccm_header_base_step(&function_type, &return_type);
  if ( backend_type_class(&return_type) == 19 && !sizeof_units(&return_type) )
  {
    return_type.derivation_count = 0;
    return_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
  }
  returns_plain_int = 0;
  returns_void = header_is_void(&return_type);
  if ( !return_type.derivation_count && (return_type.kind_qualifiers & 0xEF) == 4 )
    returns_plain_int = 1;
  return_in_memory = 0;
  if ( !returns_void )
  {
    return_type_class = backend_type_class(&return_type);
    return_rule = (SdsInstructionRuleView *)backend_select_result_rule(return_type_class, &return_in_memory);
    if ( return_in_memory )
    {
      return_location = (int)make_register_pointer_node(return_rule->opcode_dependent_aux, &return_type);
      tmpreg((SdsInstructionRule *)return_rule, 0);
      frame_pointer_mode = 3;
      codegen_expression_root = (SdsTypeHeader *)return_location;
      ccm_spill_all_temporaries();
    }
  }
  first_block = (SdsBasicBlock *)bb_beg();
  add_entry_action(first_block);
  label_list = 0;
  begin_function_scope();
  push_scope_same(function_descriptor->parameter_scope_id);
  enter_block_scope(0);
  if ( storage_class != 66 )
    parse_parameter_declarations();
  formal_area_end = frame_link_bytes + formal_area_bias;
  for ( cursor = (SdsSymbol *)function_descriptor; ; cursor->payload = formal_offset )
  {
    current_record = *next_parameter_record(&cursor, &cursor);
    if ( current_record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    current_record = cursor;
    cursor->declaration_block_scope = current_block_scope;
    if ( !current_record->type_header.kind_qualifiers )
      current_record->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    copy_words8(&type_header, &current_record->type_header.kind_qualifiers);
    formal_offset = allocate_member_offset(&formal_area_end, &type_header, 3, (void **)&cursor);
    current_record = cursor;
    if ( formal_offset >= 0 )
    {
      add_nop();
    }
    else
    {
      formal_offset = -formal_offset;
      add_param_convert();
    }
    current_record = cursor;
  }
  argument_bytes = formal_area_end - (frame_link_bytes + formal_area_bias);
  advance_counter();
  ccm_restore_diagnostic_text(&identifier_text, saved_name);
  cursor = find_symbol_of_type(4u, declarator_type);
  if ( cursor )
  {
    current_record = cursor;
    if ( cursor->record_class == 1 )
    {
      if ( compiler_options.dialect && (storage_class == 89 && (current_record->flags & 1) == 0 || cxx_linkage_differs((SdsSymbol *)cursor)) )
        report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
      copy_words8(&type_header, &current_record->type_header.kind_qualifiers);
      if ( types_assignable(&type_header, &function_type, (compiler_options.dialect != 0) | 0x40) )
      {
        if ( compiler_options.dialect && linkage_symbol && *nominal_record_label_slot(cursor) != linkage_symbol )
        {
          if ( *nominal_record_label_slot(cursor) )
            put_internal_label(*nominal_record_label_slot(cursor));
          else
            put_label(cursor->name);
          lib_fputs(str_equ, asm_output);
          put_internal_label_line(linkage_symbol);
        }
        previous_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&type_header);
        if ( !previous_descriptor )
          ccm_template_error(str_dofunc_no_barg2);
        if ( ((function_descriptor->flags_and_parameter_count & 2 ^ (unsigned char)previous_descriptor->flags_and_parameter_count) & 2) != 0 )
        {
          function_descriptor->flags_and_parameter_count &= 0x80000001;
          previous_flags = previous_descriptor->flags_and_parameter_count & 0x7FFFFFFE;
          function_descriptor->flags_and_parameter_count |= previous_flags;
        }
        else if ( descriptor_count_applies(previous_descriptor->flags_and_parameter_count) )
        {
          previous_argument_count = descriptor_argument_count(previous_descriptor);
          ccm_set_descriptor_count(function_descriptor, previous_argument_count, &identifier_text, 1);
        }
        if ( warning_enabled(compiler_options.additional_warning_level, &str_without_prototype)
          && (!compiler_options.dialect || !CCM1Q_LOW_U16(cxx_class_depth[0]))
          && (previous_descriptor->flags_and_parameter_count & 1) == 0
          && lib_strcmp(&identifier_text, prototype_exempt_name) )
        {
          report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_2);
        }
        if ( (previous_descriptor->flags_and_parameter_count & 1) != 0 )
          function_descriptor->flags_and_parameter_count |= 1u;
        current_record = cursor;
        cursor->record_class = 8;
        current_record->flags &= ~0x20u;
        current_record->flags |= 9u;
        if ( compiler_options.dialect )
          current_record->name[0] = 0;
      }
      else
      {
        if ( compiler_options.dialect )
        {
report_definition_overload_mismatch:
          cxx_report_overload_mismatch(&function_type, &type_header);
          goto compare_definition_with_declaration;
        }
        report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
      }
    }
    else
    {
      if ( !compiler_options.dialect )
        goto report_function_redefinition;
      if ( current_record->record_class == 16 || current_record->record_class == 8 )
      {
        if ( header_is_function(&current_record->type_header) )
        {
          copy_words8(&type_header, &current_record->type_header.kind_qualifiers);
          if ( !types_assignable(&function_type, &type_header, 1) )
            goto report_definition_overload_mismatch;
        }
      }
      if ( cursor->record_class == 8 && header_is_function(&cursor->type_header) )
        cursor->name[0] = 0;
      else
report_function_redefinition:
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }
  else if ( storage_class != 66
         && storage_class != 89
         && (!compiler_options.dialect || !CCM1Q_LOW_U16(cxx_class_depth[0]))
         && warning_enabled(compiler_options.additional_warning_level, &str_without_prototype)
         && lib_strcmp(&identifier_text, prototype_exempt_name_2) )
  {
    report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_4);
  }
compare_definition_with_declaration:
  if ( cxx_function_record )
  {
    if ( cxx_compare_function_types(declarator_type, (SdsTypeHeader *)(cxx_function_record + 24), 0, 0) )
      ccm_raw_template_message(str_function_definition_not_same_as_d);
    else
      copy_words8((unsigned int *)(cxx_function_record + 24), declarator_type);
  }
  if ( (function_descriptor->flags_and_parameter_count & 2) == 0 )
    argument_bytes = 0;
  ccm_set_descriptor_count(function_descriptor, argument_bytes, &identifier_text, 1);
  if ( (function_descriptor->flags_and_parameter_count & 2) == 0 )
    argument_bytes = 0;
  if ( storage_class != 66 )
  {
    current_record = (SdsSymbol *)*ccm_create_internal_symbol(&current_function_symbol, &identifier_text, 16, 1);
    if ( storage_class == 89 )
      current_record->flags |= 1u;
    copy_words8(&current_record->type_header.kind_qualifiers, &function_type);
    if ( compiler_options.dialect
      && cursor
      && cursor->record_class == 8
      && header_is_function(&cursor->type_header)
      && cursor->saved_token_position )
    {
      current_record->saved_token_position = cursor->saved_token_position;
    }
    else
    {
      current_record->saved_token_position = token_position;
      labels_used = 1;
    }
    if ( compiler_options.dialect && cursor && cursor->declared_linkage != 1 )
      current_record->declared_linkage = cursor->declared_linkage;
    ccm_install_internal_symbol(current_function_symbol, function_descriptor->parameter_scope_id);
    if ( linkage_symbol )
      *(unsigned int *)(current_function_symbol + 12) = linkage_symbol;
  }
  saved_be874 = diagnostic_function_symbol;
  diagnostic_function_symbol = current_function_symbol;
  if ( !compiler_options.dialect )
  {
    cursor = (SdsSymbol *)function_descriptor;
    for ( argument_index = 1; ; ++argument_index )
    {
      current_record = *next_parameter_record(&cursor, &cursor);
      if ( current_record->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      if ( !current_record->name[0] )
      {
        argument_context_text = diagnostic_context_text(argument_index);
        report_error_with_text(str_argument_names_required_in_fu, argument_context_text);
      }
    }
  }
  diagnostic_function_symbol = saved_be874;
  if ( compiler_options.dialect && !saved_function_symbol )
  {
    if ( cxx_local_static_dtors )
      ccm_template_error(str_dofunc_lsdtlist);
    if ( cxx_static_objects )
    {
      cxx_emit_pending_static_objects((SdsNameListBlock **)&cxx_static_objects);
      for ( cxx_static_chunk = cxx_static_objects; cxx_static_chunk; cxx_static_chunk = *(unsigned int *)cxx_static_chunk )
      {
        for ( cxx_entry_index = 0; *(short *)(cxx_static_chunk + 4) > cxx_entry_index; ++cxx_entry_index )
        {
          cxx_static_object = *(unsigned int *)(cxx_static_chunk + 4 * cxx_entry_index + 8);
          cxx_static_record = cxx_static_object;
          if ( *(unsigned char *)(cxx_static_object + 20) == 116 || *(unsigned char *)(cxx_static_record + 20) == 118 )
            append_symbol_to_block_list((SdsSymbol *)cxx_static_object, (SdsNameListBlock **)&cxx_static_initializers);
        }
      }
      cxx_static_objects = 0;
    }
  }
  frame_temporary_bytes = 0;
  frame_object_bytes = 0;
  if ( compiler_options.report_phase_timing )
    phase_begin(str_parsing_function, (const char *)current_function_symbol + 48);
  push_scope_same(function_descriptor->parameter_scope_id);
  if ( compiler_options.dialect && (peek_token() == TOKEN_COLON || cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 4) != 0) )
    cxx_member_initializers();
  if ( (parse_body(16) & 0x40) == 0 )
  {
    if ( returns_void )
    {
      if ( compiler_options.dialect && cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 8) != 0 )
        cxx_finish_destructor_body();
    }
    else
    {
      warned_function_symbol = current_function_symbol;
      if ( compiler_options.dialect )
      {
        if ( cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 4) != 0 )
        {
          constructed_object = cxx_this_symbol();
          constructed_object_node = make_variable_node(constructed_object);
          constructed_object_value = make_indirection(constructed_object_node);
          bb_eret(constructed_object_value);
        }
        else
        {
          report_message_0x12(str_no_return_value_at_closing_brace);
        }
      }
      else if ( returns_plain_int && warning_enabled(compiler_options.additional_warning_level, &implicit_int_return_warning) )
      {
        report_warning_with_text(&implicit_int_return_warning, warned_function_symbol + 48);
      }
      else if ( warning_enabled(compiler_options.additional_warning_level, &missing_return_warning) )
      {
        report_warning_with_text(&missing_return_warning, warned_function_symbol + 48);
      }
    }
    if ( return_in_memory )
      return_memory_without_value(current_block);
  }
  if ( compiler_options.dialect && cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 4) != 0 )
  {
    returns_void = 0;
    cursor = (SdsSymbol *)cxx_this_symbol();
    constructed_type_class = backend_type_class(&cursor->type_header);
    return_rule = (SdsInstructionRuleView *)backend_select_result_rule(constructed_type_class, &return_in_memory);
  }
  advance_counter();
  leave_block_scope(0);
  exit_block = bb_beg();
  if ( storage_class != 66 )
    return_label = place_new_label(17);
  for ( label = label_list; label; label = *(unsigned int *)label )
  {
    if ( *(unsigned char *)(label + 8) == 2 )
    {
      report_error_with_text(str_goto_label_was_not_defined, *(unsigned int *)(label + 4));
      define_label_here(label, 0);
    }
  }
  shift_registers = compiler_options.shift_registers_in_leaf_functions && shift_registers_allowed && !function_call_count && !has_inline_asm && !is_interrupt;
  if ( compiler_options.report_phase_timing )
    phase_end();
  clear_expression_identity_buckets();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_branch_folding, (const char *)current_function_symbol + 48);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  remove_tail_recursion((int *)first_block, exit_block);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches(first_block, 0, 1);
  split_calls((int *)first_block);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches(first_block, 0, 1);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_function, (const char *)(current_function_symbol + 48));
    dump_blocks(first_block);
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_objects, (const char *)current_function_symbol + 48);
  frame_object_bytes += find_objects(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_local_subexpressions, (const char *)current_function_symbol + 48);
  local_subexpressions(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  temporaries_closed = 1;
  if ( compiler_options.report_phase_timing )
    lib_printf(str_lifetime_analysis, (const char *)(current_function_symbol + 48));
  saved_scope_lifetimes = compiler_options.track_scope_lifetimes;
  if ( compiler_options.skip_scope_lifetimes_with_inline_asm && has_inline_asm )
    compiler_options.track_scope_lifetimes = 0;
  if ( compiler_options.track_scope_lifetimes )
  {
    scopes_found_early = 0;
    analyze_flow(first_block);
  }
  else
  {
    scopes_found_early = 1;
    assign_indexed_action_indexes(first_block);
    if ( compiler_options.dump_function_passes )
    {
      dump_definition_records();
      dump_scope_lives(first_block);
      dump_scope_blocks(first_block);
    }
    find_scopes(first_block);
    refresh_loop_analysis(first_block);
    if ( compiler_options.dump_function_passes )
      dump_blocks(first_block);
    if ( compiler_options.report_phase_timing )
      phase_begin(str_scrubbing_expressions, (const char *)current_function_symbol + 48);
    scrub_expressions(first_block);
    fold_expressions_all((int *)first_block, 0, &fold_changes);
    copy_definition_ranges(first_block);
    if ( compiler_options.report_phase_timing )
      phase_end();
    if ( compiler_options.dump_function_passes )
      dump_blocks(first_block);
  }
  compiler_options.track_scope_lifetimes = saved_scope_lifetimes;
  if ( frame_pointer_mode )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_early_code_forced_a_frame_p, (const char *)(current_function_symbol + 48));
  }
  else if ( (compiler_options.omit_frame_pointer || storage_class == 66 && (*(unsigned char *)(current_function_symbol + 9) & 0x40) != 0)
         && ccm_internal_stack_adjustment
         && (frame_mode_bytes = formal_area_end + frame_temporary_bytes + stack_alignment + frame_object_bytes, frame_mode_bytes < 0x8000) )
  {
    if ( frame_mode_bytes < 128 )
      frame_pointer_mode = 1;
    else
      frame_pointer_mode = 2;
    if ( compiler_options.dump_function_passes )
      lib_printf(str_trying_frame_pointer_elimin, (const char *)(current_function_symbol + 48), frame_pointer_mode == 1 ? 8 : 16);
  }
  else
  {
    frame_pointer_mode = 3;
    if ( compiler_options.dump_function_passes )
      lib_printf(str_frame_pointer_elimination_n, (const char *)(current_function_symbol + 48));
  }
  if ( frame_pointer_mode != 3 )
  {
    registers_taken &= ~register_masks[frame_register];
    reserved_registers &= ~register_masks[frame_register];
    if ( is_interrupt )
      *(unsigned int *)(current_function_symbol + 8) |= 0x20000000u;
    *(unsigned int *)(current_function_symbol + 8) |= 0x100000u;
    function_descriptor->declaration_flags |= 0x100000u;
    cursor = (SdsSymbol *)function_descriptor;
    while ( 1 )
    {
      current_record = *next_parameter_record(&cursor, &cursor);
      if ( current_record->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      current_record->payload -= frame_link_bytes;
    }
    for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
    {
      if ( scope_owner->membership_index != -1 )
      {
        cursor = (SdsSymbol *)scope_owner->source_analysis_or_payload;
        if ( cursor )
        {
          if ( (cursor->flags & 0x200) != 0 )
            scope_owner->guarded_source_value -= frame_link_bytes;
        }
      }
    }
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_allocating_resources, (const char *)current_function_symbol + 48);
  if ( !scopes_found_early )
    find_scopes(first_block);
  init_index_chunks(statement_count, registers_taken, allocation_size);
  opt_freq(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
    dump_blocks(first_block);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_scrubbing_expressions_ii, (const char *)current_function_symbol + 48);
  postflag_collapse((int *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_scrubbing_expressions_iii, (const char *)current_function_symbol + 48);
  check_post_pre();
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
    dump_blocks(first_block);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_generating_code, (const char *)current_function_symbol + 48);
  backend_begin_saved_codegen_context();
  genblk(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( emitted_stack_pop_bytes != requested_stack_pop_bytes )
    ccm_template_error(str_dofunc_dirty_stack);
  if ( return_in_memory && !compiler_options.dialect )
  {
    return_pointer_node = make_register_pointer_node(return_rule->opcode_dependent_aux, &return_type);
    tmpreg((SdsInstructionRule *)return_rule, 0);
    return_source = make_indirection(return_pointer_node);
    return_destination = make_indirection((SdsExpression *)return_location);
    return_copy = make_assignment(EXPR_ASSIGN, return_destination, return_source);
    codexp(0, &return_copy->type_header);
  }
  if ( !error_count && compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && !compiler_options.omit_debug_lifetimes )
  {
    if ( compiler_options.report_phase_timing )
      phase_begin(str_extending_lives, (const char *)current_function_symbol + 48);
    extend_lives();
    if ( compiler_options.report_phase_timing )
      phase_end();
    if ( compiler_options.report_phase_timing )
      phase_begin(str_removing_lives, (const char *)current_function_symbol + 48);
    remove_lives();
    if ( compiler_options.report_phase_timing )
      phase_end();
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_shifting_registers, (const char *)current_function_symbol + 48);
  for ( register_index = 0; register_index < (int)(unsigned char)register_count; ++register_index )
    register_shift_map[register_index] = register_index;
  cursor = (SdsSymbol *)function_descriptor;
  while ( 1 )
  {
    current_record = *next_parameter_record(&cursor, &cursor);
    if ( current_record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    if ( shift_registers && (current_record->record_class == SDS_SYMBOL_REGISTER_OBJECT || current_record->record_class == SDS_SYMBOL_SPLIT_OBJECT) )
      shift_record_registers(cursor);
  }
  frame_locals = 0;
  for ( cursor = (SdsSymbol *)current_function_symbol; cursor; cursor = cursor->next )
  {
    current_record = cursor;
    if ( cursor->record_class == SDS_SYMBOL_FORMAL_LIST )
    {
      do
        current_record = *next_parameter_record(&cursor, &cursor);
      while ( current_record->record_class != SDS_SYMBOL_FORMAL_END );
    }
    else if ( current_record->record_class == SDS_SYMBOL_FRAME_OBJECT || current_record->record_class == SDS_SYMBOL_REGISTER_OBJECT || current_record->record_class == SDS_SYMBOL_SPLIT_OBJECT )
    {
      if ( warning_enabled(compiler_options.additional_warning_level, str_unused_symbol_in_function, warning_argument_1, warning_argument_2) && (current_record->flags & 0x40000A) == 0 )
        report_format2_0x1b(str_unused_symbol_in_function, (int)current_record->name, current_function_symbol + 48);
      if ( compiler_options.allocate_registers_by_frequency
        && warning_enabled(compiler_options.additional_warning_level, str_unreachable_symbol_in_funct, warning_argument_1, warning_argument_2)
        && (current_record->flags & 2) != 0
        && (current_record->flags & 0xC00000) == 0 )
      {
        report_format2_0x1b(str_unreachable_symbol_in_funct, (int)current_record->name, current_function_symbol + 48);
      }
      frame_locals = frame_low_offset((int **)cursor, (signed int)frame_locals);
      current_record = cursor;
      if ( shift_registers && (current_record->record_class == SDS_SYMBOL_REGISTER_OBJECT || current_record->record_class == SDS_SYMBOL_SPLIT_OBJECT) )
        shift_record_registers(cursor);
      if ( compiler_options.dialect && cxx_static_objects )
        unlink_internal_symbol_from_hash(cursor);
    }
  }
  if ( shift_registers )
  {
    for ( register_index = 0; register_index < (int)(unsigned char)register_count; ++register_index )
    {
      if ( (~reserved_registers & registers_taken & register_masks[register_index]) == register_masks[register_index]
        && register_shift_map[register_index] == register_index )
      {
        shift_register(register_index);
      }
    }
  }
  if ( compiler_options.report_phase_timing )
    phase_end();
  for ( allocation_size = absorb_open_spills(allocation_size, (int)frame_locals); (-allocation_size & (stack_alignment - 1)) != 0; --allocation_size )
    ;
  needs_frame_link = !compiler_options.omit_frame_pointer && (storage_class != 66 || (*(unsigned char *)(current_function_symbol + 9) & 0x40) == 0)
     || frame_pointer_mode == 3 && (frame_link_bytes + formal_area_bias != formal_area_end || allocation_size);
  negative_frame_size = -allocation_size;
  frame_entry_index = derivation_entry_count(&function_type);
  set_derivation((int)&function_type, frame_entry_index, 0, negative_frame_size);
  if ( is_interrupt )
    unsaved_registers = scratch_registers & ~interrupt_saved_registers;
  else
    unsaved_registers = scratch_registers;
  registers_taken = ~(unsaved_registers | reserved_registers)
                                       & (scratch_registers_used | registers_taken);
  registers_word = registers_taken | (!needs_frame_link ? 0x40000000 : 0);
  registers_entry_index = derivation_entry_count(&function_type);
  set_derivation((int)&function_type, registers_entry_index + 1, 0, registers_word);
  select_section(0);
  if ( returns_void || return_in_memory )
    endfrm(needs_frame_link, is_interrupt, argument_bytes, -1);
  else
    endfrm(needs_frame_link, is_interrupt, argument_bytes, return_rule->opcode_dependent_aux);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  if ( storage_class != 66 && *(unsigned int *)(return_label + 12) )
  {
    select_section(0);
    put_stmt_label_line(*(unsigned int *)(return_label + 12) + 1);
  }
  check_output_stream((int)asm_output);
  temporaries_closed = 0;
  if ( compiler_options.emit_function_trailer )
  {
    if ( compiler_options.function_trailer_lines )
      trailer_lines = compiler_options.function_trailer_lines;
    else
      trailer_lines = default_trailer_lines;
    select_section(0);
    for ( trailer_line = 0; trailer_lines > trailer_line; ++trailer_line )
    {
      lib_fputs(trailer_line_text, asm_output);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(10, asm_output);
      else
        *asm_output->_ptr++ = 10;
    }
    check_output_stream((int)asm_output);
  }
  saved_bd604 = current_section;
  current_section = 0;
  asm_output = final_output;
  begin_frame(needs_frame_link);
  select_section(0);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_code_peepholer, (const char *)current_function_symbol + 48);
  run_code_peepholer();
  if ( compiler_options.report_phase_timing )
    phase_end();
  current_section = saved_bd604;
  frame_pointer_mode = saved_frame_pointer_mode;
  reserved_registers = saved_reserved_registers;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  init_generation(first_block);
  if ( compiler_options.dialect && !saved_function_symbol && cxx_static_objects )
  {
    cxx_emit_pending_static_objects((SdsNameListBlock **)&cxx_static_objects);
    cxx_static_objects = 0;
  }
  vfree((char *)node_pool, (unsigned int)memory_mark);
  if ( compiler_options.dialect && !saved_function_symbol && cxx_local_static_dtors )
  {
    cxx_emit_local_static_dtors();
    cxx_local_static_dtors = 0;
  }
  return_label = saved_return_label;
  current_function_symbol = saved_function_symbol;
  return_location = saved_return_location;
  ccm_copy_bytes_forward(&return_type, saved_return_type, 0x14u);
  function_block_scope = saved_be880;
  allocation_size = saved_frame_size;
  registers_taken = saved_registers_taken;
  compiler_options.dump_function_passes = saved_function_dump;
  return saved_function_dump;
}
