#include "compiler_abi.h"
#include "function_codegen.h"
#include "expression_operands.h"
#include "label_text.h"
#include "driver_streams.h"
#include "type_queries.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "flow_lists.h"
#include "record_copy.h"
#include "expression_splitting.h"
#include "expression_evaluation.h"
#include "symbol_lookup.h"
#include "memory_options.h"
#include "frontend_scope.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "address_increments.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "goto_labels.h"

extern int allocation_size;
extern int registers_taken;
extern int return_label;
extern int reserved_registers;
extern int tail_merged_flag;
extern int stack_directive_emitted;
extern int ccm_adjusted_negative_constant;
extern char temporaries_closed;
extern SdsTypeHeader return_type;
void reuse_entries_clear(int);
int genblk(SdsBasicBlock *first_block);
extern SdsBasicBlock *unit_block;
void init_generation(struct SdsBasicBlock *);
SdsPendingAddressIncrement *reset_counter_once(int reset);
extern char has_inline_asm;
extern int function_call_count;
extern char shift_registers;
SdsExpression **node_allocate(SdsExpression **output);
int exchange_unit_flag(char);
extern unsigned int scratch_registers_used;
extern SdsTypeHeader function_type;
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_dofunc_no_barg[];
unsigned int unmark_parameters(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int report_format_0x12(char *Format, int);
extern char str_interrupt_function_has_argu[];
extern char identifier_text;
extern char str_interrupt_function_has_non[];
int listing_note_label(char *Buffer, int);
extern char listing_open;
int select_section(int);
char *backend_save_operand_text(char *Source);
char *lib_strcpy(char *Destination, const char *Source);
int ccm_new_internal_name_id(void);
int put_export_line(char *Buffer);
extern char current_storage_class;
extern SdsSymbol *cxx_function_record;
int put_function_label(char *Buffer, int);
int reset_spill_records(void);
int backend_type_class(SdsTypeHeader *type_header);
int sizeof_units(SdsTypeHeader *type_header);
extern char returns_plain_int;
extern char returns_void;
extern int return_in_memory;
extern SdsInstructionRuleView *return_rule;
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path);
SdsExpression *make_register_pointer_node(unsigned int register_id, SdsTypeHeader *source);
int tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern SdsTypeHeader *codegen_expression_root;
void ccm_spill_all_temporaries(void);
int bb_beg(void);
int add_entry_action(SdsBasicBlock *block);
short push_scope_same(short);
int parse_parameter_declarations(void);
extern int frame_link_bytes;
extern int formal_area_bias;
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
int allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
SdsAction *add_nop(void);
SdsAction *add_param_convert(void);
void ccm_restore_diagnostic_text(char *Destination, char *Source);
int report_error_with_text(char *Format, int);
extern char str_inconsistent_linkage_for[];
int cxx_linkage_differs(SdsSymbol *);
int put_internal_label(unsigned int);
int put_label(char *Buffer);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_equ[];
int put_internal_label_line(unsigned int);
extern char str_dofunc_no_barg2[];
unsigned int descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
int descriptor_count_applies(unsigned int flags_and_parameter_count);
int report_format2_0x1b(char *Format, int, int);
extern char str_without_prototype;
extern char str_definition_2[];
int warning_enabled(int, char *, ...);
extern SdsClassLookupState cxx_class_depth;
int lib_strcmp(const char *Str1, const char *Str2);
extern char prototype_exempt_name[];
char cxx_report_overload_mismatch(SdsTypeHeader *, SdsTypeHeader *);
extern char str_type_mismatch_on[];
int header_is_function(SdsTypeHeader *type_header);
extern char str_identifier_redefined[];
extern char str_definition_4[];
extern char prototype_exempt_name_2[];
int ccm_raw_template_message(char *Source);
extern char str_function_definition_not_same_as_d[];
int cxx_compare_function_types(SdsTypeHeader *, SdsTypeHeader *, int, int);
unsigned int *ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int token_position;
extern char labels_used;
int ccm_install_internal_symbol(int, int);
extern int diagnostic_function_symbol;
unsigned int diagnostic_context_text(int);
extern char str_argument_names_required_in_fu[];
extern char str_dofunc_lsdtlist[];
extern int cxx_local_static_dtors;
SdsNameListBlock *cxx_emit_pending_static_objects(SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_objects;
SdsNameListBlock *append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern int cxx_static_initializers;
extern int frame_temporary_bytes;
extern int frame_object_bytes;
long phase_begin(const char *format, const char *name);
extern char str_parsing_function[];
void cxx_member_initializers(void);
int peek_token(void);
void cxx_finish_destructor_body(void);
SdsSymbol *cxx_this_symbol(void);
SdsExpression *make_variable_node(int);
int bb_eret(SdsExpression *);
int report_message_0x12(char *Source);
extern char str_no_return_value_at_closing_brace[];
int report_warning_with_text(char *Format, int);
extern char implicit_int_return_warning;
extern char missing_return_warning;
unsigned int return_memory_without_value(int);
unsigned int place_new_label(int);
extern char str_goto_label_was_not_defined[];
extern char shift_registers_allowed;
int phase_end(void);
int clear_expression_identity_buckets(void);
extern char str_branch_folding[];
unsigned int dump_blocks(SdsBasicBlock *);
int fold_branches(unsigned int *, int, int);
int lib_printf(const char *const Format, ...);
extern char str_function[];
extern char str_finding_objects[];
int find_objects(unsigned int *);
extern char str_local_subexpressions[];
int local_subexpressions(SdsBasicBlock *first_block);
extern char str_lifetime_analysis[];
int analyze_flow(void *first_block);
int assign_indexed_action_indexes(void *first_block);
int dump_definition_records(void);
unsigned int dump_variant_frequencies(SdsBasicBlock *);
unsigned int dump_invariant_frequencies(SdsBasicBlock *);
int refresh_loop_analysis(void *source_context);
extern char str_scrubbing_expressions[];
int scrub_expressions(SdsBasicBlock *first_block);
unsigned int copy_definition_ranges(SdsBasicBlock *);
extern char str_early_code_forced_a_frame_p[];
extern char str_trying_frame_pointer_elimin[];
extern char str_frame_pointer_elimination_n[];
extern unsigned int ccm_internal_stack_adjustment;
extern int stack_alignment;
extern unsigned int register_masks[24];
extern int frame_register;
extern SdsSourceScopeOwner *scope_owner_list;
extern char str_allocating_resources[];
int init_index_chunks(unsigned int, int, int);
extern unsigned int statement_count;
void opt_freq(void *phase_graph);
extern char str_scrubbing_expressions_ii[];
int postflag_collapse(int *);
extern char str_scrubbing_expressions_iii[];
int check_post_pre(void);
extern char str_generating_code[];
void backend_begin_saved_codegen_context(void);
extern char str_dofunc_dirty_stack[];
extern int emitted_stack_pop_bytes;
extern int requested_stack_pop_bytes;
void codexp(SdsInstructionRule *, SdsTypeHeader *);
extern char str_extending_lives[];
int extend_lives(void);
extern char str_removing_lives[];
SdsSourceScopeOwner *remove_lives(void);
extern int error_count;
extern char str_shifting_registers[];
extern int register_shift_map[24];
extern char register_count;
int shift_record_registers(SdsSymbol *record);
extern char str_unused_symbol_in_function[];
extern char str_unreachable_symbol_in_funct[];
int frame_low_offset(const SdsSymbol *symbol, int lowest_offset);
int unlink_internal_symbol_from_hash(SdsSymbol *);
int shift_register(int);
int absorb_open_spills(int, int stack_offset);
int derivation_entry_count(SdsTypeHeader *type_header);
extern unsigned int scratch_registers;
extern int interrupt_saved_registers;
int endfrm(int, int, int, int);
int lib_flsbuf(int Ch, FILE *File);
int put_stmt_label_line(unsigned int);
int check_output_stream(int);
extern int default_trailer_lines;
extern char *trailer_line_text;
extern int current_section;
extern FILE *final_output;
int begin_frame(int);
extern char str_code_peepholer[];
int run_code_peepholer(void);
extern SdsVirtualPool *node_pool;
void cxx_emit_local_static_dtors(void);
static int assign_function_parameter_offsets(SdsFunctionDescriptor *function_descriptor)
{
  SdsTypeHeader type_header;
  SdsSymbol *current_record;
  int formal_area_end;
  SdsSymbol *cursor;
  int formal_offset;

  formal_area_end = frame_link_bytes + formal_area_bias;
  for ( cursor = (SdsSymbol *)function_descriptor; ; cursor->payload = formal_offset )
  {
    current_record = *next_parameter_record(&cursor, &cursor);
    if ( current_record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    current_record = cursor;
    cursor->declaration_block_scope = (unsigned int)current_block_scope;
    if ( !current_record->type_header.kind_qualifiers )
      current_record->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    copy_type_header(&type_header, &current_record->type_header.kind_qualifiers);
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
  return formal_area_end;
}

static SdsSymbol *match_function_declaration(SdsTypeHeader *declarator_type, SdsFunctionDescriptor *function_descriptor,
                                              int storage_class, unsigned int linkage_symbol)
{
  unsigned int previous_argument_count;
  unsigned int previous_flags;
  SdsFunctionDescriptor *previous_descriptor;
  SdsTypeHeader type_header;
  SdsSymbol *current_record;
  SdsSymbol *cursor;

  cursor = find_symbol_of_type(SDS_LOOKUP_AT_OR_ABOVE_FLOOR, declarator_type);
  if ( cursor )
  {
    current_record = cursor;
    if ( cursor->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION )
    {
      if ( compiler_options.dialect && (storage_class == TOKEN_KEYWORD_STATIC && (current_record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) == 0 || cxx_linkage_differs((SdsSymbol *)cursor)) )
        report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
      copy_type_header(&type_header, &current_record->type_header.kind_qualifiers);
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
          && (!compiler_options.dialect || !cxx_class_depth.depth)
          && (previous_descriptor->flags_and_parameter_count & 1) == 0
          && lib_strcmp(&identifier_text, prototype_exempt_name) )
        {
          report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_2);
        }
        if ( (previous_descriptor->flags_and_parameter_count & 1) != 0 )
          function_descriptor->flags_and_parameter_count |= 1u;
        current_record = cursor;
        cursor->record_class = SDS_SYMBOL_DEFINITION;
        current_record->flags &= ~SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
        current_record->flags |= SDS_SYMBOL_INTERNAL_LINKAGE | SDS_SYMBOL_SUPPRESS_OUTPUT;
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
      if ( current_record->record_class == SDS_SYMBOL_FUNCTION_ENTRY || current_record->record_class == SDS_SYMBOL_DEFINITION )
      {
        if ( header_is_function(&current_record->type_header) )
        {
          copy_type_header(&type_header, &current_record->type_header.kind_qualifiers);
          if ( !types_assignable(&function_type, &type_header, 1) )
            goto report_definition_overload_mismatch;
        }
      }
      if ( cursor->record_class == SDS_SYMBOL_DEFINITION && header_is_function(&cursor->type_header) )
        cursor->name[0] = 0;
      else
report_function_redefinition:
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }
  else if ( storage_class != SDS_SYNTHESIZED_FUNCTION
         && storage_class != TOKEN_KEYWORD_STATIC
         && (!compiler_options.dialect || !cxx_class_depth.depth)
         && warning_enabled(compiler_options.additional_warning_level, &str_without_prototype)
         && lib_strcmp(&identifier_text, prototype_exempt_name_2) )
  {
    report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_4);
  }
compare_definition_with_declaration:
  if ( cxx_function_record )
  {
    if ( cxx_compare_function_types(declarator_type, &cxx_function_record->type_header, 0, 0) )
      ccm_raw_template_message(str_function_definition_not_same_as_d);
    else
      cxx_function_record->type_header = *declarator_type;
  }
  return cursor;
}

static void check_function_parameter_names(SdsFunctionDescriptor *function_descriptor)
{
  int argument_context_text;
  int argument_index;
  SdsSymbol *current_record;
  int diagnostic_symbol_before_definition;
  SdsSymbol *cursor;

  diagnostic_symbol_before_definition = diagnostic_function_symbol;
  diagnostic_function_symbol = (int)current_function_symbol;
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
  diagnostic_function_symbol = diagnostic_symbol_before_definition;
}

static int parse_and_close_function_body(SdsFunctionDescriptor *function_descriptor, int storage_class,
                                         int (*parse_body)(int flags))
{
  SdsSymbol *constructed_object;
  SdsExpression *constructed_object_node;
  SdsExpression *constructed_object_value;
  int constructed_type_class;
  SdsSymbol *warned_function_symbol;
  SdsTypeHeader type_header;
  int exit_block;
  SdsSymbol *cursor;
  SdsGotoLabel *label;

  frame_temporary_bytes = 0;
  frame_object_bytes = 0;
  if ( compiler_options.report_phase_timing )
    phase_begin(str_parsing_function, current_function_symbol->name);
  push_scope_same(function_descriptor->parameter_scope_id);
  if ( compiler_options.dialect && (peek_token() == TOKEN_COLON || cxx_function_record && (cxx_function_record->member_function_flags & SDS_MEMBER_CONSTRUCTOR) != 0) )
    cxx_member_initializers();
  if ( (parse_body(SDS_PARSE_FUNCTION_BODY) & SDS_STATEMENT_UNREACHABLE) == 0 )
  {
    if ( returns_void )
    {
      if ( compiler_options.dialect && cxx_function_record && (cxx_function_record->member_function_flags & SDS_MEMBER_DESTRUCTOR) != 0 )
        cxx_finish_destructor_body();
    }
    else
    {
      warned_function_symbol = current_function_symbol;
      if ( compiler_options.dialect )
      {
        if ( cxx_function_record && (cxx_function_record->member_function_flags & SDS_MEMBER_CONSTRUCTOR) != 0 )
        {
          constructed_object = cxx_this_symbol();
          constructed_object_node = make_variable_node((int)constructed_object);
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
        report_warning_with_text(&implicit_int_return_warning, (int)warned_function_symbol->name);
      }
      else if ( warning_enabled(compiler_options.additional_warning_level, &missing_return_warning) )
      {
        report_warning_with_text(&missing_return_warning, (int)warned_function_symbol->name);
      }
    }
    if ( return_in_memory )
      return_memory_without_value((int)current_block);
  }
  if ( compiler_options.dialect && cxx_function_record && (cxx_function_record->member_function_flags & SDS_MEMBER_CONSTRUCTOR) != 0 )
  {
    returns_void = 0;
    cursor = cxx_this_symbol();
    constructed_type_class = backend_type_class(&cursor->type_header);
    return_rule = (SdsInstructionRuleView *)backend_select_result_rule(constructed_type_class, &return_in_memory);
  }
  advance_counter();
  leave_block_scope(0);
  exit_block = bb_beg();
  if ( storage_class != SDS_SYNTHESIZED_FUNCTION )
    return_label = place_new_label(SDS_SYMBOL_FUNCTION_EXIT);
  for ( label = label_list; label; label = label->next )
  {
    if ( label->state == SDS_GOTO_LABEL_UNRESOLVED )
    {
      report_error_with_text(str_goto_label_was_not_defined, (int)label->name);
      define_label_here(label, 0);
    }
  }
  return exit_block;
}

static void fold_function_branches(SdsBasicBlock *first_block, int exit_block)
{
  clear_expression_identity_buckets();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_branch_folding, current_function_symbol->name);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  remove_tail_recursion((SdsSourceFlowBlock *)first_block, (SdsSourceFlowBlock *)exit_block);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches((unsigned int *)first_block, 0, 1);
  split_calls((SdsSourceFlowBlock *)first_block);
  if ( compiler_options.dump_branch_folding )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches((unsigned int *)first_block, 0, 1);
  if ( compiler_options.report_phase_timing )
    phase_end();
}

static int analyze_function_objects(SdsBasicBlock *first_block)
{
  unsigned int fold_changes;
  char saved_scope_lifetimes;
  int scopes_found_early;

  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_function, current_function_symbol->name);
    dump_blocks(first_block);
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_objects, current_function_symbol->name);
  frame_object_bytes += find_objects((unsigned int *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_local_subexpressions, current_function_symbol->name);
  local_subexpressions(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  temporaries_closed = 1;
  if ( compiler_options.report_phase_timing )
    lib_printf(str_lifetime_analysis, current_function_symbol->name);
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
      dump_variant_frequencies(first_block);
      dump_invariant_frequencies(first_block);
    }
    find_scopes(first_block);
    refresh_loop_analysis(first_block);
    if ( compiler_options.dump_function_passes )
      dump_blocks(first_block);
    if ( compiler_options.report_phase_timing )
      phase_begin(str_scrubbing_expressions, current_function_symbol->name);
    scrub_expressions(first_block);
    fold_expressions_all(first_block, 0, &fold_changes);
    copy_definition_ranges(first_block);
    if ( compiler_options.report_phase_timing )
      phase_end();
    if ( compiler_options.dump_function_passes )
      dump_blocks(first_block);
  }
  compiler_options.track_scope_lifetimes = saved_scope_lifetimes;
  return scopes_found_early;
}

static void choose_function_frame(SdsFunctionDescriptor *function_descriptor, int storage_class,
                                  int formal_area_end, int is_interrupt)
{
  SdsSourceScopeOwner *scope_owner;
  int frame_mode_bytes;
  SdsSymbol *current_record;
  SdsSymbol *cursor;

  if ( frame_pointer_mode )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_early_code_forced_a_frame_p, current_function_symbol->name);
  }
  else if ( (compiler_options.omit_frame_pointer || storage_class == SDS_SYNTHESIZED_FUNCTION && (current_function_symbol->flags & SDS_SYMBOL_INLINE) != 0)
         && ccm_internal_stack_adjustment
         && (frame_mode_bytes = formal_area_end + frame_temporary_bytes + stack_alignment + frame_object_bytes, frame_mode_bytes < 0x8000) )
  {
    if ( frame_mode_bytes < 128 )
      frame_pointer_mode = SDS_FRAME_STACK_BYTE_DISPLACEMENT;
    else
      frame_pointer_mode = SDS_FRAME_STACK_WORD_DISPLACEMENT;
    if ( compiler_options.dump_function_passes )
      lib_printf(str_trying_frame_pointer_elimin, current_function_symbol->name, frame_pointer_mode == SDS_FRAME_STACK_BYTE_DISPLACEMENT ? 8 : 16);
  }
  else
  {
    frame_pointer_mode = SDS_FRAME_POINTER_REQUIRED;
    if ( compiler_options.dump_function_passes )
      lib_printf(str_frame_pointer_elimination_n, current_function_symbol->name);
  }
  if ( frame_pointer_mode != SDS_FRAME_POINTER_REQUIRED )
  {
    registers_taken &= ~register_masks[frame_register];
    reserved_registers &= ~register_masks[frame_register];
    if ( is_interrupt )
      current_function_symbol->flags |= SDS_INTERRUPT_WITHOUT_FRAME_POINTER;
    current_function_symbol->flags |= SDS_FUNCTION_OMIT_FRAME_POINTER;
    function_descriptor->declaration_flags |= SDS_FUNCTION_OMIT_FRAME_POINTER;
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
          if ( (cursor->flags & SDS_SYMBOL_FORMAL_PARAMETER) != 0 )
            scope_owner->guarded_source_value -= frame_link_bytes;
        }
      }
    }
  }
}

static void allocate_function_resources(SdsBasicBlock *first_block, int scopes_found_early)
{
  if ( compiler_options.report_phase_timing )
    phase_begin(str_allocating_resources, current_function_symbol->name);
  if ( !scopes_found_early )
    find_scopes(first_block);
  init_index_chunks(statement_count, registers_taken, allocation_size);
  opt_freq(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
    dump_blocks(first_block);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_scrubbing_expressions_ii, current_function_symbol->name);
  postflag_collapse((int *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_scrubbing_expressions_iii, current_function_symbol->name);
  check_post_pre();
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
    dump_blocks(first_block);
}

static void generate_function_body(SdsBasicBlock *first_block)
{
  SdsExpression *return_destination;
  SdsExpression *return_copy;
  SdsExpression *return_source;
  SdsTypeHeader type_header;
  SdsExpression *return_pointer_node;

  if ( compiler_options.report_phase_timing )
    phase_begin(str_generating_code, current_function_symbol->name);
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
    return_destination = make_indirection(return_location);
    return_copy = make_assignment(EXPR_ASSIGN, return_destination, return_source);
    codexp(0, &return_copy->type_header);
  }
  if ( !error_count && compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && !compiler_options.omit_debug_lifetimes )
  {
    if ( compiler_options.report_phase_timing )
      phase_begin(str_extending_lives, current_function_symbol->name);
    extend_lives();
    if ( compiler_options.report_phase_timing )
      phase_end();
    if ( compiler_options.report_phase_timing )
      phase_begin(str_removing_lives, current_function_symbol->name);
    remove_lives();
    if ( compiler_options.report_phase_timing )
      phase_end();
  }
}

static int finish_register_allocation(SdsFunctionDescriptor *function_descriptor)
{
  const char *warning_argument_1;
  const char *warning_argument_2;
  int frame_locals;
  unsigned char register_index;
  SdsSymbol *current_record;
  SdsSymbol *cursor;

  if ( compiler_options.report_phase_timing )
    phase_begin(str_shifting_registers, current_function_symbol->name);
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
  for ( cursor = current_function_symbol; cursor; cursor = cursor->next )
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
        report_format2_0x1b(str_unused_symbol_in_function, (int)current_record->name, (int)current_function_symbol->name);
      if ( compiler_options.allocate_registers_by_frequency
        && warning_enabled(compiler_options.additional_warning_level, str_unreachable_symbol_in_funct, warning_argument_1, warning_argument_2)
        && (current_record->flags & 2) != 0
        && (current_record->flags & 0xC00000) == 0 )
      {
        report_format2_0x1b(str_unreachable_symbol_in_funct, (int)current_record->name, (int)current_function_symbol->name);
      }
      frame_locals = frame_low_offset(cursor, frame_locals);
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
  return frame_locals;
}

static int write_function_epilogue(int storage_class, int formal_area_end, int argument_bytes,
                                   int frame_locals, int is_interrupt)
{
  int frame_entry_index;
  int registers_entry_index;
  int negative_frame_size;
  int registers_word;
  unsigned int unsaved_registers;
  int trailer_lines;
  int trailer_line;
  int needs_frame_link;

  for ( allocation_size = absorb_open_spills(allocation_size, frame_locals); (-allocation_size & (stack_alignment - 1)) != 0; --allocation_size )
    ;
  needs_frame_link = !compiler_options.omit_frame_pointer && (storage_class != SDS_SYNTHESIZED_FUNCTION || (current_function_symbol->flags & SDS_SYMBOL_INLINE) == 0)
     || frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED && (frame_link_bytes + formal_area_bias != formal_area_end || allocation_size);
  negative_frame_size = -allocation_size;
  frame_entry_index = derivation_entry_count(&function_type);
  set_derivation(&function_type, frame_entry_index, 0, negative_frame_size);
  if ( is_interrupt )
    unsaved_registers = scratch_registers & ~interrupt_saved_registers;
  else
    unsaved_registers = scratch_registers;
  registers_taken = ~(unsaved_registers | reserved_registers)
                                       & (scratch_registers_used | registers_taken);
  registers_word = registers_taken | (!needs_frame_link ? 0x40000000 : 0);
  registers_entry_index = derivation_entry_count(&function_type);
  set_derivation(&function_type, registers_entry_index + 1, 0, registers_word);
  select_section(0);
  if ( returns_void || return_in_memory )
    endfrm(needs_frame_link, is_interrupt, argument_bytes, -1);
  else
    endfrm(needs_frame_link, is_interrupt, argument_bytes, return_rule->opcode_dependent_aux);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  if ( storage_class != SDS_SYNTHESIZED_FUNCTION && ((const SdsSymbol *)return_label)->generated_label )
  {
    select_section(0);
    put_stmt_label_line(((const SdsSymbol *)return_label)->generated_label + 1);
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
  return needs_frame_link;
}

static void prepare_function_result(void)
{
  int return_type_class;

  ccm_header_base_step(&function_type, &return_type);
  if ( backend_type_class(&return_type) == 19 && !sizeof_units(&return_type) )
  {
    return_type.derivation_count = 0;
    return_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
  }
  returns_plain_int = 0;
  returns_void = header_is_void(&return_type);
  if ( !return_type.derivation_count && (return_type.kind_qualifiers & ~CCM1Q_TYPE_IMPLICIT_SIGNEDNESS) == CCM1Q_TYPE_KIND_INT )
    returns_plain_int = 1;
  return_in_memory = 0;
  if ( !returns_void )
  {
    return_type_class = backend_type_class(&return_type);
    return_rule = (SdsInstructionRuleView *)backend_select_result_rule(return_type_class, &return_in_memory);
    if ( return_in_memory )
    {
      return_location = make_register_pointer_node(return_rule->opcode_dependent_aux, &return_type);
      tmpreg((SdsInstructionRule *)return_rule, 0);
      frame_pointer_mode = SDS_FRAME_POINTER_REQUIRED;
      codegen_expression_root = &return_location->type_header;
      ccm_spill_all_temporaries();
    }
  }
}

typedef struct SavedFunctionState {
  SdsSymbol *function_symbol;
  SdsExpression *return_location;
  SdsBlockScope *function_scope;
  SdsTypeHeader return_type;
  SdsInstructionRuleView *return_rule;
  int return_label;
  int return_in_memory;
  char returns_void;
  char returns_plain_int;
  int frame_size;
  int registers_taken;
  int reserved_registers;
  unsigned char frame_pointer_mode;
  int function_dump;
} SavedFunctionState;

char compile_function_definition(SdsTypeHeader *declarator_type, int storage_class, int (*parse_body)(int))
{
  const SavedFunctionState enclosing = {
    .function_symbol = current_function_symbol,
    .return_location = return_location,
    .function_scope = function_block_scope,
    .return_type = return_type,
    .return_rule = return_rule,
    .return_label = return_label,
    .return_in_memory = return_in_memory,
    .returns_void = returns_void,
    .returns_plain_int = returns_plain_int,
    .frame_size = allocation_size,
    .registers_taken = registers_taken,
    .reserved_registers = reserved_registers,
    .frame_pointer_mode = frame_pointer_mode,
    .function_dump = compiler_options.dump_function_passes,
  };
  const char *static_label_text;
  const char *linkage_label_text;
  SdsSymbol *formal_records;
  char *saved_name;
  int argument_bytes;
  int frame_locals;
  unsigned int linkage_symbol;
  int section_before_final_output;
  char is_interrupt;
  SdsExpression *memory_mark;
  SdsFunctionDescriptor *function_descriptor;
  SdsBasicBlock *first_block;
  SdsSymbol *current_record;
  int exit_block;
  int formal_area_end;
  int needs_frame_link;
  SdsSymbol *cursor;
  int scopes_found_early;

  linkage_symbol = 0;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  ccm_adjusted_negative_constant = 0;
  temporaries_closed = 0;
  return_label = 0;
  registers_taken = reserved_registers;
  allocation_size = 0;
  frame_pointer_mode = SDS_FRAME_UNDECIDED;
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
  if ( storage_class == TOKEN_KEYWORD_EXTERN )
    storage_class = 0;
  copy_type_derivations(declarator_type, &function_type, 2);
  function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_dofunc_no_barg);
  unmark_parameters(&function_type);
  ccm_header_base_step(&function_type, &return_type);
  if ( is_interrupt )
  {
    formal_records = function_descriptor->formal_records;
    if ( !formal_records || formal_records->record_class != SDS_SYMBOL_FORMAL_END )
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
  if ( storage_class == SDS_SYNTHESIZED_FUNCTION )
  {
    static_label_text = format_internal_label(current_function_symbol->generated_label);
    lib_strcpy(&identifier_text, static_label_text);
  }
  else if ( compiler_options.dialect && (current_storage_class || cxx_function_record) )
  {
    cursor = find_symbol_of_type(SDS_LOOKUP_AT_OR_ABOVE_FLOOR, declarator_type);
    if ( cursor && types_assignable(declarator_type, &cursor->type_header.kind_qualifiers, 1) )
      linkage_symbol = *nominal_record_label_slot(cursor);
    if ( !linkage_symbol )
      linkage_symbol = ccm_new_internal_name_id();
    linkage_label_text = format_internal_label(linkage_symbol);
    lib_strcpy(&identifier_text, linkage_label_text);
  }
  else if ( storage_class != TOKEN_KEYWORD_STATIC )
  {
    put_export_line(&identifier_text);
  }
  put_function_label(&identifier_text, is_interrupt);
  select_section(0);
  ccm1q_output_begin();
  reset_spill_records();
  prepare_function_result();
  first_block = (SdsBasicBlock *)bb_beg();
  add_entry_action(first_block);
  label_list = 0;
  begin_function_scope();
  push_scope_same(function_descriptor->parameter_scope_id);
  enter_block_scope(0);
  if ( storage_class != SDS_SYNTHESIZED_FUNCTION )
    parse_parameter_declarations();

  formal_area_end = assign_function_parameter_offsets(function_descriptor);
  argument_bytes = formal_area_end - (frame_link_bytes + formal_area_bias);
  advance_counter();
  ccm_restore_diagnostic_text(&identifier_text, saved_name);
  cursor = match_function_declaration(declarator_type, function_descriptor, storage_class, linkage_symbol);
  if ( (function_descriptor->flags_and_parameter_count & 2) == 0 )
    argument_bytes = 0;
  ccm_set_descriptor_count(function_descriptor, argument_bytes, &identifier_text, 1);
  if ( (function_descriptor->flags_and_parameter_count & 2) == 0 )
    argument_bytes = 0;
  if ( storage_class != SDS_SYNTHESIZED_FUNCTION )
  {
    unsigned int symbol_address;

    ccm_create_internal_symbol(&symbol_address, &identifier_text, SDS_SYMBOL_FUNCTION_ENTRY, 1);
    current_record = (SdsSymbol *)symbol_address;
    current_function_symbol = current_record;
    if ( storage_class == TOKEN_KEYWORD_STATIC )
      current_record->flags |= SDS_SYMBOL_INTERNAL_LINKAGE;
    copy_type_header(&current_record->type_header.kind_qualifiers, &function_type);
    if ( compiler_options.dialect
      && cursor
      && cursor->record_class == SDS_SYMBOL_DEFINITION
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
    ccm_install_internal_symbol((int)current_function_symbol, function_descriptor->parameter_scope_id);
    if ( linkage_symbol )
      current_function_symbol->generated_label = linkage_symbol;
  }
  check_function_parameter_names(function_descriptor);
  if ( compiler_options.dialect && !enclosing.function_symbol )
  {
    if ( cxx_local_static_dtors )
      ccm_template_error(str_dofunc_lsdtlist);
    if ( cxx_static_objects )
    {
      cxx_emit_pending_static_objects(&cxx_static_objects);
      for ( const SdsNameListBlock *chunk = cxx_static_objects; chunk; chunk = chunk->next )
      {
        for ( int index = 0; index < chunk->count; ++index )
        {
          SdsSymbol *symbol = chunk->records[index];
          if ( symbol->record_class == SDS_SYMBOL_STRUCT_TAG || symbol->record_class == SDS_SYMBOL_UNION_TAG )
            append_symbol_to_block_list(symbol, (SdsNameListBlock **)&cxx_static_initializers);
        }
      }
      cxx_static_objects = 0;
    }
  }

  exit_block = parse_and_close_function_body(function_descriptor, storage_class, parse_body);
  shift_registers = compiler_options.shift_registers_in_leaf_functions && shift_registers_allowed && !function_call_count && !has_inline_asm && !is_interrupt;
  if ( compiler_options.report_phase_timing )
    phase_end();
  fold_function_branches(first_block, exit_block);
  scopes_found_early = analyze_function_objects(first_block);
  choose_function_frame(function_descriptor, storage_class, formal_area_end, is_interrupt);

  allocate_function_resources(first_block, scopes_found_early);
  generate_function_body(first_block);

  frame_locals = finish_register_allocation(function_descriptor);
  needs_frame_link = write_function_epilogue(storage_class, formal_area_end, argument_bytes,
                                           frame_locals, is_interrupt);
  section_before_final_output = current_section;
  current_section = 0;
  asm_output = final_output;
  begin_frame(needs_frame_link);
  select_section(0);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_code_peepholer, current_function_symbol->name);
  run_code_peepholer();
  if ( compiler_options.report_phase_timing )
    phase_end();
  current_section = section_before_final_output;
  frame_pointer_mode = enclosing.frame_pointer_mode;
  reserved_registers = enclosing.reserved_registers;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  init_generation(first_block);
  if ( compiler_options.dialect && !enclosing.function_symbol && cxx_static_objects )
  {
    cxx_emit_pending_static_objects(&cxx_static_objects);
    cxx_static_objects = 0;
  }
  vfree(node_pool, (unsigned int)memory_mark);
  if ( compiler_options.dialect && !enclosing.function_symbol && cxx_local_static_dtors )
  {
    cxx_emit_local_static_dtors();
    cxx_local_static_dtors = 0;
  }
  return_label = enclosing.return_label;
  current_function_symbol = enclosing.function_symbol;
  return_location = enclosing.return_location;
  return_type = enclosing.return_type;
  return_rule = enclosing.return_rule;
  return_in_memory = enclosing.return_in_memory;
  returns_void = enclosing.returns_void;
  returns_plain_int = enclosing.returns_plain_int;
  function_block_scope = enclosing.function_scope;
  allocation_size = enclosing.frame_size;
  registers_taken = enclosing.registers_taken;
  compiler_options.dump_function_passes = enclosing.function_dump;
  return enclosing.function_dump;
}
