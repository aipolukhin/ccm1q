/* Scans a function body, records the inline candidate and restores the enclosing function and parser state. Both native callers discard EAX. */
#include "compiler_abi.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
#include "symbol_kinds.h"
extern char str_unused_symbol_in_function[];
extern int allocation_size;
extern int registers_taken;
extern SdsTypeHeader return_type;
extern int function_block_scope;
extern int current_block_scope;
extern SdsSymbol *current_function_symbol;
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern int label_list;
extern int function_call_count;
extern int block_nesting_depth;
extern short scope_initializer_counts[64];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader function_type;
extern int __cdecl save_action_context(int, unsigned int *);
extern int current_block;
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern SdsTokenReplay *token_recording_stream;
extern unsigned int cxx_saved_member_replay[5];
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream);
extern int next_token();
extern SdsTokenReplay *token_replay_list;
extern char position_saved;
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int ccm_new_internal_name_id();
extern char current_storage_class;
extern SdsSymbol *cxx_function_record;
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_dofunc_no_barg_2[];
extern unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char returns_plain_int;
extern char returns_void;
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern int return_in_memory;
extern SdsInstructionRuleView *return_rule;
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern int begin_function_scope();
extern short __cdecl push_scope_same(short);
extern unsigned int *__cdecl enter_block_scope(int);
extern int home_frames_off;
extern int parse_parameter_declarations();
extern int frame_link_bytes;
extern int formal_area_bias;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern void advance_counter();
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern char __cdecl report_warning_with_text(char *Format, int);
extern char inline_function_linkage_warning;
extern char str_dofunc_no_barg2_2[];
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern int __cdecl descriptor_count_applies(unsigned int flags_04);
extern int __cdecl report_format2_0x1b(char *Format, int, int);
extern char str_without_prototype;
extern char str_definition[];
extern int __cdecl warning_enabled(int, char *);
extern SdsClassLookupState cxx_class_depth;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_main_2[];
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *declared_type, SdsTypeHeader *prior_type);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_identifier_redefined[];
extern char str_definition_6[];
extern char ccm1q_ref_text_main_3[];
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_function_definition_not_same_as_d_2[];
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);
extern char str_function_called_before_defined_a[];
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int __cdecl ccm_install_internal_symbol(int, int);
extern int peek_token();
extern int token_position;
extern char labels_used;
extern int cxx_saved_inline_count;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_inline_owner_records;
extern short __cdecl queue_cxx_static_initializer(SdsSymbol *symbol);
extern int internal_symbol_tail;
extern int symbol_use_limit_active;
extern short symbol_use_limit_position;
extern char *symbol_use_limit_message;
extern char str_illegal_reference_to_auto_variab[];
extern int scope_stack_top;
extern int statement_kinds_seen;
extern int __cdecl cxx_inline_parameter_flags(void);
extern SdsSymbol *single_expression_record;
extern void cxx_member_initializers(void);
extern char str_no_return_value_at_closing_brace_2[];
extern void cxx_finish_destructor_body(void);
extern int __cdecl compound_statement(int);
extern void __cdecl leave_block_scope(int);
extern char str_goto_label_was_not_defined[];
extern char str_unused_symbol_in_function[];
extern int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *symbol);
extern SdsNameListBlock *cxx_inline_fragments;
extern SdsNameListBlock *cxx_inline_scope_markers;
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern void *__cdecl cxx_store_default_argument(SdsSymbol *expression_record, SdsSymbol *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count);
extern int __cdecl restore_action_context(int, int *);
extern SdsSymbol *cxx_inline_method_static_record;
void __cdecl cxx_scan_function_for_inline(SdsTypeHeader *definition_type, int definition_token, int use_saved_tokens);

void __cdecl cxx_scan_function_for_inline(SdsTypeHeader *definition_type, int definition_token, int use_saved_tokens)
{
  int return_type_class;
  unsigned int previous_argument_bytes;
  char *saved_function_name;
  SdsSymbol *local_declaration_head;
  int requested_count;
  int function_label;
  int saved_allocation_size;
  int saved_registers_taken;
  struct {
    SdsTypeHeader type;
    unsigned short initializer_counts[64];
  } saved_function_state;
  SdsFunctionDescriptor *prior_descriptor;
  SdsExpression *output;
  int body_token;
  SdsTypeHeader comparison_type;
  SdsFunctionDescriptor *definition_descriptor;
  int saved_call_count;
  char needs_redeclaration_fixup;
  unsigned char saved_return_state[20];
  int saved_action_context[3];
  int saved_nesting_depth;
  int saved_function_scope;
  SdsSymbol *saved_function_symbol;
  SdsSymbol *symbol;
  int saved_replay_flag;
  int saved_block_scope;
  int saved_label_list;
  SdsSymbol *cursor;
  int parameter_flags;
  int brace_depth;
  int label_cursor;

  function_label = 0;
  needs_redeclaration_fixup = 0;
  /* Save the enclosing function state before scanning a nested definition. */
  saved_allocation_size = allocation_size;
  saved_registers_taken = registers_taken;
  ccm_copy_bytes_forward(saved_return_state, &return_type, sizeof(saved_return_state));
  saved_function_scope = function_block_scope;
  saved_block_scope = current_block_scope;
  saved_function_symbol = current_function_symbol;
  saved_function_name = backend_save_operand_text(&identifier_text);
  saved_label_list = label_list;
  saved_call_count = function_call_count;
  saved_nesting_depth = block_nesting_depth;
  do
    saved_function_state.initializer_counts[block_nesting_depth] = scope_initializer_counts[block_nesting_depth];
  while ( block_nesting_depth-- );
  copy_words8(&saved_function_state.type.kind_qualifiers, &function_type.kind_qualifiers);
  save_action_context(current_block, saved_action_context);
  node_allocate(&output);
  if ( definition_token == 77 )
    definition_token = 0;
  if ( use_saved_tokens )
  {
    token_recording_stream = (SdsTokenReplay *)cxx_saved_member_replay;
    initialize_token_replay((SdsTokenReplay *)cxx_saved_member_replay);
    brace_depth = 0;
    while ( 1 )
    {
      body_token = next_token();
      if ( body_token == TOKEN_END_OF_FILE )
        break;
      if ( body_token == TOKEN_RIGHT_BRACE && !--brace_depth )
        break;
      if ( body_token == TOKEN_LEFT_BRACE )
        ++brace_depth;
    }
    token_recording_stream = 0;
    token_replay_list = (SdsTokenReplay *)cxx_saved_member_replay;
    saved_replay_flag = position_saved;
    position_saved = 0;
  }
  if ( current_storage_class || cxx_function_record )
  {
    cursor = find_symbol_of_type(4u, definition_type);
    if ( cursor && types_assignable(definition_type, &cursor->type_header.kind_qualifiers, 1) )
      function_label = *nominal_record_label_slot(cursor);
    if ( !function_label )
      function_label = ccm_new_internal_name_id();
  }
  copy_type_derivations(definition_type, (int)&function_type, 2);
  definition_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&function_type);
  if ( !definition_descriptor )
    ccm_template_error(str_dofunc_no_barg_2);
  unmark_parameters(&function_type);
  ccm_header_base_step(&function_type, &return_type);
  returns_plain_int = 0;
  returns_void = header_is_void(&return_type);
  if ( !return_type.derivation_count && (return_type.kind_qualifiers & 0xEF) == 4 )
    returns_plain_int = 1;
  if ( backend_type_class(&return_type) == 19 && !sizeof_units(&return_type) )
  {
    return_type.derivation_count = 0;
    return_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
  }
  return_in_memory = 0;
  if ( !returns_void )
  {
    return_type_class = backend_type_class(&return_type);
    return_rule = (SdsInstructionRuleView *)backend_select_result_rule(return_type_class, &return_in_memory);
  }
  label_list = 0;
  begin_function_scope();
  push_scope_same(definition_descriptor->parameter_scope_id);
  enter_block_scope(0);
  home_frames_off = 1;
  parse_parameter_declarations();
  allocation_size = frame_link_bytes + formal_area_bias;
  for ( cursor = (SdsSymbol *)definition_descriptor; ; cursor->payload = parameter_flags )
  {
    symbol = *next_parameter_record(&cursor, &cursor);
    if ( symbol->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    symbol->declaration_block_scope = current_block_scope;
    if ( !symbol->type_header.kind_qualifiers )
    {
      symbol = cursor;
      cursor->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    }
    copy_words8(&comparison_type, &symbol->type_header.kind_qualifiers);
    parameter_flags = allocate_member_offset(&allocation_size, &comparison_type, 3, (void **)&cursor);
    symbol = cursor;
  }
  requested_count = allocation_size - (frame_link_bytes + formal_area_bias);
  advance_counter();
  ccm_restore_diagnostic_text(&identifier_text, saved_function_name);
  cursor = find_symbol_of_type(4u, definition_type);
  if ( cursor )
  {
    symbol = cursor;
    if ( cursor->record_class == 1 )
    {
      if ( definition_token == 89 && (symbol->flags & 1) == 0 || symbol->declared_linkage != current_storage_class )
      {
        report_warning_with_text(&inline_function_linkage_warning, (int)&identifier_text);
        cursor->flags |= 1u;
        needs_redeclaration_fixup = 1;
      }
      copy_words8(&comparison_type, &symbol->type_header.kind_qualifiers);
      if ( !types_assignable(&function_type, &comparison_type, 1) )
        goto incompatible_prototype;
      prior_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&comparison_type);
      if ( !prior_descriptor )
        ccm_template_error(str_dofunc_no_barg2_2);
      if ( ((definition_descriptor->flags_and_parameter_count & 2 ^ (unsigned char)prior_descriptor->flags_and_parameter_count) & 2) != 0 )
      {
        definition_descriptor->flags_and_parameter_count &= 0x80000001;
        definition_descriptor->flags_and_parameter_count |= prior_descriptor->flags_and_parameter_count & 0x7FFFFFFE;
      }
      else if ( descriptor_count_applies(prior_descriptor->flags_and_parameter_count) )
      {
        previous_argument_bytes = descriptor_argument_count(prior_descriptor);
        ccm_set_descriptor_count(definition_descriptor, previous_argument_bytes, &identifier_text, 1);
      }
      if ( warning_enabled(compiler_options.additional_warning_level, &str_without_prototype)
        && (!compiler_options.dialect || !cxx_class_depth.depth)
        && (prior_descriptor->flags_and_parameter_count & 1) == 0
        && lib_strcmp(&identifier_text, ccm1q_ref_text_main_2) )
      {
        report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition);
      }
      if ( (prior_descriptor->flags_and_parameter_count & 1) != 0 )
        definition_descriptor->flags_and_parameter_count |= 1u;
    }
    else
    {
      copy_words8(&comparison_type, &symbol->type_header.kind_qualifiers);
      if ( (symbol->record_class == 16 || symbol->record_class == 8)
        && header_is_function(&comparison_type)
        && !types_assignable(&function_type, &comparison_type, 1) )
      {
incompatible_prototype:
        cxx_report_overload_mismatch(&function_type, &comparison_type);
        goto finish_function_declaration;
      }
      report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }
  else if ( definition_token != 89
         && (!compiler_options.dialect || !cxx_class_depth.depth)
         && warning_enabled(compiler_options.additional_warning_level, &str_without_prototype)
         && lib_strcmp(&identifier_text, ccm1q_ref_text_main_3) )
  {
    report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_6);
  }
finish_function_declaration:
  if ( cxx_function_record )
  {
    if ( cxx_compare_function_types(definition_type, &cxx_function_record->type_header, 0, 0) )
      ccm_raw_template_message(str_function_definition_not_same_as_d_2);
    else
      copy_words8(&cxx_function_record->type_header.kind_qualifiers, definition_type);
    if ( (cxx_function_record->flags & 0x4000) == 0 && cursor && cursor->record_class == 1 )
      ccm_raw_template_message(str_function_called_before_defined_a);
    cxx_function_record->flags |= 0x4000u;
  }
  if ( (definition_descriptor->flags_and_parameter_count & 2) == 0 )
    requested_count = 0;
  ccm_set_descriptor_count(definition_descriptor, requested_count, &identifier_text, 1);
  if ( cursor && cursor->record_class == 1 )
  {
    current_function_symbol = cursor;
  }
  else
  {
    ccm_create_internal_symbol((int *)&current_function_symbol, &identifier_text, 8, 1);
    ccm_install_internal_symbol((int)current_function_symbol, definition_descriptor->parameter_scope_id);
  }
  body_token = peek_token();
  symbol = current_function_symbol;
  current_function_symbol->record_class = 8;
  symbol->flags &= ~0x20u;
  symbol->flags |= 0x4009u;
  if ( function_label )
    *nominal_record_label_slot(symbol) = function_label;
  copy_words8(&symbol->type_header.kind_qualifiers, &function_type);
  symbol->saved_token_position = token_position;
  labels_used = 1;
  symbol->payload = cxx_saved_inline_count;
  if ( token_replay_list->current )
    append_symbol_to_block_list((SdsSymbol *)token_replay_list->current, &cxx_inline_owner_records);
  else
    append_symbol_to_block_list((SdsSymbol *)token_replay_list->first, &cxx_inline_owner_records);
  if ( needs_redeclaration_fixup )
    queue_cxx_static_initializer(cursor);
  local_declaration_head = (SdsSymbol *)internal_symbol_tail;
  allocation_size = 0;
  if ( *(unsigned short *)scope_stack_top )
  {
    symbol_use_limit_active = 1;
    symbol_use_limit_position = definition_descriptor->parameter_scope_id;
    symbol_use_limit_message = str_illegal_reference_to_auto_variab;
  }
  push_scope_same(definition_descriptor->parameter_scope_id);
  /* Keep the scan results and the saved token range for deferred compilation. */
  statement_kinds_seen = cxx_inline_parameter_flags();
  single_expression_record = 0;
  if ( body_token == TOKEN_COLON || cxx_function_record && (cxx_function_record->member_function_flags & 4) != 0 )
    cxx_member_initializers();
  if ( (compound_statement(528) & 0x40) == 0 )
  {
    if ( !returns_void && (!cxx_function_record || (cxx_function_record->member_function_flags & 4) == 0) )
    {
      statement_kinds_seen |= 0x200u;
      ccm_raw_template_message(str_no_return_value_at_closing_brace_2);
    }
    if ( cxx_function_record && (cxx_function_record->member_function_flags & 8) != 0 )
      cxx_finish_destructor_body();
  }
  advance_counter();
  leave_block_scope(0);
  symbol_use_limit_active = 0;
  home_frames_off = 0;
  for ( label_cursor = label_list; label_cursor; label_cursor = *(unsigned int *)label_cursor )
  {
    if ( *(unsigned char *)(label_cursor + 8) == 2 )
      report_error_with_text(str_goto_label_was_not_defined, *(unsigned int *)(label_cursor + 4));
  }
  for ( cursor = local_declaration_head->next; cursor; cursor = cursor->next )
  {
    symbol = cursor;
    if ( cursor->record_class == SDS_SYMBOL_FORMAL_LIST )
    {
      do
        symbol = *next_parameter_record(&cursor, &cursor);
      while ( symbol->record_class != SDS_SYMBOL_FORMAL_END );
    }
    else if ( symbol->record_class == SDS_SYMBOL_FRAME_OBJECT || symbol->record_class == SDS_SYMBOL_REGISTER_OBJECT || symbol->record_class == SDS_SYMBOL_SPLIT_OBJECT )
    {
      if ( warning_enabled(compiler_options.additional_warning_level, str_unused_symbol_in_function) && (symbol->flags & 0x40000A) == 0 )
        report_format2_0x1b(str_unused_symbol_in_function, (int)symbol->name, (int)current_function_symbol->name);
      cursor->flags |= 8u;
      if ( (statement_kinds_seen & 0xFFFFFFEF) != 0 || !single_expression_record )
        cursor->flags &= ~2u;
      unlink_internal_symbol_from_hash(cursor);
    }
    else if ( symbol->record_class >= 8 && symbol->record_class <= 95 || symbol->record_class == 100 )
    {
      statement_kinds_seen |= 0x80u;
      cursor->flags |= 8u;
      unlink_internal_symbol_from_hash(cursor);
    }
    else if ( symbol->record_class == SDS_SYMBOL_STRUCT_TAG
           || symbol->record_class == SDS_SYMBOL_UNION_TAG
           || symbol->record_class == SDS_SYMBOL_ENUM_TAG
           || symbol->record_class == SDS_SYMBOL_MEMBER
           || symbol->record_class == SDS_SYMBOL_TYPEDEF
           || symbol->record_class == SDS_SYMBOL_INTEGRAL_CONSTANT )
    {
      cursor->flags |= 8u;
      unlink_internal_symbol_from_hash(cursor);
    }
  }
  if ( (statement_kinds_seen & 0xFFFFFFEF) != 0 )
  {
    output = 0;
    append_symbol_to_block_list(0, &cxx_inline_fragments);
    append_symbol_to_block_list((SdsSymbol *)output, &cxx_inline_scope_markers);
  }
  else
  {
    if ( !single_expression_record )
      single_expression_record = (SdsSymbol *)make_int_constant(0);
    cxx_store_default_argument(single_expression_record, local_declaration_head, &cxx_inline_fragments, &cxx_inline_scope_markers, 0, 0);
  }
  ++cxx_saved_inline_count;
  if ( use_saved_tokens )
  {
    token_replay_list = 0;
    position_saved = saved_replay_flag;
  }
  /* Restore the action stream and parser state of the enclosing definition. */
  restore_action_context(current_block, saved_action_context);
  copy_words8(&function_type.kind_qualifiers, &saved_function_state.type.kind_qualifiers);
  block_nesting_depth = saved_nesting_depth;
  do
    scope_initializer_counts[saved_nesting_depth] = saved_function_state.initializer_counts[saved_nesting_depth];
  while ( saved_nesting_depth-- );
  function_call_count = saved_call_count;
  label_list = saved_label_list;
  cxx_inline_method_static_record = current_function_symbol;
  current_function_symbol = saved_function_symbol;
  ccm_copy_bytes_forward(&return_type, saved_return_state, 0x14u);
  current_block_scope = saved_block_scope;
  function_block_scope = saved_function_scope;
  allocation_size = saved_allocation_size;
  registers_taken = saved_registers_taken;
}
