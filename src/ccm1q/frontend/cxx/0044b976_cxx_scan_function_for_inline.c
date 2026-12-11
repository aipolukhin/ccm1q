/* 0044b976 cxx_scan_function_for_inline (READ: IDA. Scans a function body, records the inline candidate and restores the enclosing function and parser state. Both native callers discard EAX.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char str_unused_symbol_in_function[] __asm__("s_unused_symbol_'%s'_in_function_'_004a6ba0");
extern int allocation_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern int function_block_scope __asm__("DAT_004be880");
extern int current_block_scope __asm__("DAT_004be878");
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern int label_list __asm__("DAT_004be7e8");
extern int function_call_count __asm__("DAT_004bd674");
extern int block_nesting_depth __asm__("DAT_004be870");
extern __int16 scope_initializer_counts[64] __asm__("DAT_004be760");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern int __cdecl save_action_context(int, _DWORD *) __asm__("FUN_0040a9e7");
extern int current_block __asm__("DAT_004bd66c");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern _DWORD cxx_saved_member_replay[5] __asm__("DAT_004b8660");
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream) __asm__("FUN_004337b3");
extern int next_token() __asm__("FUN_0041a750");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern char position_saved __asm__("DAT_004be4d2");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern char current_storage_class __asm__("DAT_004bdc14");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_dofunc_no_barg_004a7488[] __asm__("s_dofunc_-_no_barg_004a7488");
extern unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00435880");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern char returns_plain_int __asm__("DAT_004bd691");
extern char returns_void __asm__("DAT_004bd690");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern int return_in_memory __asm__("DAT_004bd68c");
extern SDSRuleCandidate *return_rule __asm__("DAT_004bd688");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern int begin_function_scope() __asm__("FUN_0040ab24");
extern __int16 __cdecl push_scope_same(__int16) __asm__("FUN_0047b240");
extern _DWORD *__cdecl enter_block_scope(int) __asm__("FUN_0040ab60");
extern int home_frames_off __asm__("DAT_004be754");
extern int parse_parameter_declarations() __asm__("FUN_00468b8e");
extern int frame_link_bytes __asm__("DAT_004bc480");
extern int formal_area_bias __asm__("DAT_004bc784");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern char __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char ccm1q_ref_004a749c __asm__("DAT_004a749c");
extern char str_dofunc_no_barg2_004a74bc[] __asm__("s_dofunc_-_no_barg2_004a74bc");
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");
extern int __cdecl report_format2_0x1b(char *Format, int, int) __asm__("FUN_0048f7c0");
extern char str_without_prototype __asm__("DAT_004a1c00");
extern char str_definition[] __asm__("s_definition_004a74d8");
extern BOOL __cdecl warning_enabled(int, char *) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a74d0[] __asm__("DAT_004a74d0");
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *declared_type, SdsTypeHeaderCandidate *prior_type) __asm__("FUN_0042bce0");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern char str_definition_004a74ec[] __asm__("s_definition_004a74ec");
extern char ccm1q_ref_004a74e4[] __asm__("DAT_004a74e4");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_function_definition_not_same_as_d_004a74f8[] __asm__("s_function_definition_not_same_as_d_004a74f8");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");
extern char str_function_called_before_defined_a[] __asm__("s_function_called_before_defined_a_004a7524");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int token_position __asm__("DAT_004be4d4");
extern char labels_used __asm__("DAT_004bd6f8");
extern int cxx_saved_inline_count __asm__("DAT_004bd61c");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_inline_owner_records __asm__("DAT_004bd620");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol) __asm__("FUN_0044cd96");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int symbol_use_limit_active __asm__("DAT_004bd6d0");
extern __int16 symbol_use_limit_position __asm__("DAT_004bd6d4");
extern char *symbol_use_limit_message __asm__("DAT_004bd6cc");
extern char str_illegal_reference_to_auto_variab[] __asm__("s_illegal_reference_to_auto_variab_004a7550");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern int __cdecl cxx_inline_parameter_flags(void) __asm__("FUN_0044cdf5");
extern SdsNominalRecordCandidate *single_expression_record __asm__("DAT_004be7e4");
extern void cxx_member_initializers(void) __asm__("FUN_00425210");
extern char str_no_return_value_at_closing_brace_004a7578[] __asm__("s_no_return_value_at_closing_brace_004a7578");
extern void cxx_finish_destructor_body(void) __asm__("FUN_0043afe9");
extern int __cdecl compound_statement(int) __asm__("FUN_00411770");
extern void __cdecl leave_block_scope(int) __asm__("FUN_0040ac04");
extern char str_goto_label_was_not_defined[] __asm__("s_goto_label_'%s'_was_not_defined_004a6bf8");
extern char str_unused_symbol_in_function[] __asm__("s_unused_symbol_'%s'_in_function_'_004a6ba0");
extern int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *symbol) __asm__("FUN_0042ffa2");
extern SdsNameListBlock *cxx_inline_fragments __asm__("DAT_004bd618");
extern SdsNameListBlock *cxx_inline_scope_markers __asm__("DAT_004bd614");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern void *__cdecl cxx_store_default_argument(SdsNominalRecordCandidate *expression_record, SdsNominalRecordCandidate *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count) __asm__("FUN_0042c6c2");
extern int __cdecl restore_action_context(int, int *) __asm__("FUN_0040aa11");
extern SdsNominalRecordCandidate *cxx_inline_method_static_record __asm__("DAT_004b8674");
void __cdecl cxx_scan_function_for_inline(SdsTypeHeaderCandidate *definition_type, int definition_token, int use_saved_tokens) __asm__("FUN_0044b976");

void __cdecl cxx_scan_function_for_inline(SdsTypeHeaderCandidate *definition_type, int definition_token, int use_saved_tokens)
{
  int return_type_class;
  unsigned int previous_argument_bytes;
  char *saved_function_name;
  SdsNominalRecordCandidate *local_declaration_head;
  int requested_count;
  int function_label;
  int saved_allocation_size;
  int saved_registers_taken;
  struct {
    SdsTypeHeaderCandidate type;
    _WORD initializer_counts[64];
  } saved_function_state;
  SdsFunctionDescriptorCandidate *prior_descriptor;
  SdsNodeCandidate *output;
  int body_token;
  SdsTypeHeaderCandidate comparison_type;
  SdsFunctionDescriptorCandidate *definition_descriptor;
  int saved_call_count;
  char needs_redeclaration_fixup;
  _BYTE saved_return_state[20];
  int saved_action_context[3];
  int saved_nesting_depth;
  int saved_function_scope;
  SdsNominalRecordCandidate *saved_function_symbol;
  SdsNominalRecordCandidate *symbol;
  int saved_replay_flag;
  int saved_block_scope;
  int saved_label_list;
  SdsNominalRecordCandidate *cursor;
  int parameter_flags;
  int brace_depth;
  int label_cursor;

  function_label = 0;
  needs_redeclaration_fixup = 0;
  /* Save the enclosing function state before scanning a nested definition. */
  saved_allocation_size = allocation_size;
  saved_registers_taken = registers_taken;
  qmemcpy(saved_return_state, &return_type, sizeof(saved_return_state));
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
      if ( body_token == 63 )
        break;
      if ( body_token == 40 && !--brace_depth )
        break;
      if ( body_token == 39 )
        ++brace_depth;
    }
    token_recording_stream = nullptr;
    token_replay_list = (SdsTokenReplay *)cxx_saved_member_replay;
    saved_replay_flag = position_saved;
    position_saved = 0;
  }
  if ( current_storage_class || cxx_function_record )
  {
    cursor = find_symbol_of_type(4u, definition_type);
    if ( cursor && types_assignable(definition_type, &cursor->type_header_18.kind_qualifiers, 1) )
      function_label = *nominal_record_label_slot(cursor);
    if ( !function_label )
      function_label = ccm_new_internal_name_id();
  }
  copy_type_derivations(definition_type, (int)&function_type, 2);
  definition_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&function_type);
  if ( !definition_descriptor )
    ccm_template_error(str_dofunc_no_barg_004a7488);
  unmark_parameters(&function_type);
  ccm_header_base_step(&function_type, &return_type);
  returns_plain_int = 0;
  returns_void = header_is_void(&return_type);
  if ( !return_type.derivation_count && (return_type.kind_qualifiers & 0xEF) == 4 )
    returns_plain_int = 1;
  if ( backend_type_class(&return_type) == 19 && !sizeof_units(&return_type) )
  {
    return_type.derivation_count = 0;
    return_type.kind_qualifiers = 4;
  }
  return_in_memory = 0;
  if ( !returns_void )
  {
    return_type_class = backend_type_class(&return_type);
    return_rule = (SDSRuleCandidate *)backend_select_result_rule(return_type_class, &return_in_memory);
  }
  label_list = 0;
  begin_function_scope();
  push_scope_same(definition_descriptor->unknown_parameter_state_10);
  enter_block_scope(0);
  home_frames_off = 1;
  parse_parameter_declarations();
  allocation_size = frame_link_bytes + formal_area_bias;
  for ( cursor = (SdsNominalRecordCandidate *)definition_descriptor; ; *(_DWORD *)&cursor->flags_04 = parameter_flags )
  {
    symbol = *next_parameter_record(&cursor, &cursor);
    if ( symbol->record_class_14 == 115 )
      break;
    symbol->declaration_block_scope_2c = current_block_scope;
    if ( !symbol->type_header_18.kind_qualifiers )
    {
      symbol = cursor;
      cursor->type_header_18.kind_qualifiers = 4;
    }
    copy_words8(&comparison_type, &symbol->type_header_18.kind_qualifiers);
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
    if ( cursor->record_class_14 == 1 )
    {
      if ( definition_token == 89 && (symbol->flags_08 & 1) == 0 || symbol->declared_linkage_15 != current_storage_class )
      {
        report_warning_with_text(&ccm1q_ref_004a749c, (int)&identifier_text);
        cursor->flags_08 |= 1u;
        needs_redeclaration_fixup = 1;
      }
      copy_words8(&comparison_type, &symbol->type_header_18.kind_qualifiers);
      if ( !types_assignable(&function_type, &comparison_type, 1) )
        goto incompatible_prototype;
      prior_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&comparison_type);
      if ( !prior_descriptor )
        ccm_template_error(str_dofunc_no_barg2_004a74bc);
      if ( ((definition_descriptor->flags_and_argument_count_04 & 2 ^ (unsigned __int8)prior_descriptor->flags_and_argument_count_04) & 2) != 0 )
      {
        definition_descriptor->flags_and_argument_count_04 &= 0x80000001;
        definition_descriptor->flags_and_argument_count_04 |= prior_descriptor->flags_and_argument_count_04 & 0x7FFFFFFE;
      }
      else if ( descriptor_count_applies(prior_descriptor->flags_and_argument_count_04) )
      {
        previous_argument_bytes = descriptor_argument_count(prior_descriptor);
        ccm_set_descriptor_count(definition_descriptor, previous_argument_bytes, &identifier_text, 1);
      }
      if ( warning_enabled(opt_19, &str_without_prototype)
        && (!opt_50_dialect || !cxx_class_depth.depth)
        && (prior_descriptor->flags_and_argument_count_04 & 1) == 0
        && lib_strcmp(&identifier_text, ccm1q_ref_004a74d0) )
      {
        report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition);
      }
      if ( (prior_descriptor->flags_and_argument_count_04 & 1) != 0 )
        definition_descriptor->flags_and_argument_count_04 |= 1u;
    }
    else
    {
      copy_words8(&comparison_type, &symbol->type_header_18.kind_qualifiers);
      if ( (symbol->record_class_14 == 16 || symbol->record_class_14 == 8)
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
         && (!opt_50_dialect || !cxx_class_depth.depth)
         && warning_enabled(opt_19, &str_without_prototype)
         && lib_strcmp(&identifier_text, ccm1q_ref_004a74e4) )
  {
    report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_004a74ec);
  }
finish_function_declaration:
  if ( cxx_function_record )
  {
    if ( cxx_compare_function_types(definition_type, &cxx_function_record->type_header_18, 0, 0) )
      ccm_raw_template_message(str_function_definition_not_same_as_d_004a74f8);
    else
      copy_words8(&cxx_function_record->type_header_18.kind_qualifiers, definition_type);
    if ( (cxx_function_record->flags_08 & 0x4000) == 0 && cursor && cursor->record_class_14 == 1 )
      ccm_raw_template_message(str_function_called_before_defined_a);
    cxx_function_record->flags_08 |= 0x4000u;
  }
  if ( (definition_descriptor->flags_and_argument_count_04 & 2) == 0 )
    requested_count = 0;
  ccm_set_descriptor_count(definition_descriptor, requested_count, &identifier_text, 1);
  if ( cursor && cursor->record_class_14 == 1 )
  {
    current_function_symbol = cursor;
  }
  else
  {
    ccm_create_internal_symbol((int *)&current_function_symbol, &identifier_text, 8, 1);
    ccm_install_internal_symbol((int)current_function_symbol, definition_descriptor->unknown_parameter_state_10);
  }
  body_token = peek_token();
  symbol = current_function_symbol;
  current_function_symbol->record_class_14 = 8;
  symbol->flags_08 &= ~0x20u;
  symbol->flags_08 |= 0x4009u;
  if ( function_label )
    *nominal_record_label_slot(symbol) = function_label;
  copy_words8(&symbol->type_header_18.kind_qualifiers, &function_type);
  symbol->saved_token_position_12 = token_position;
  labels_used = 1;
  *(_DWORD *)&symbol->flags_04 = cxx_saved_inline_count;
  if ( token_replay_list->current )
    append_symbol_to_block_list((SdsNominalRecordCandidate *)token_replay_list->current, &cxx_inline_owner_records);
  else
    append_symbol_to_block_list((SdsNominalRecordCandidate *)token_replay_list->first, &cxx_inline_owner_records);
  if ( needs_redeclaration_fixup )
    queue_cxx_static_initializer(cursor);
  local_declaration_head = (SdsNominalRecordCandidate *)internal_symbol_tail;
  allocation_size = 0;
  if ( *(_WORD *)scope_stack_top )
  {
    symbol_use_limit_active = 1;
    symbol_use_limit_position = definition_descriptor->unknown_parameter_state_10;
    symbol_use_limit_message = str_illegal_reference_to_auto_variab;
  }
  push_scope_same(definition_descriptor->unknown_parameter_state_10);
  /* Keep the scan results and the saved token range for deferred compilation. */
  statement_kinds_seen = cxx_inline_parameter_flags();
  single_expression_record = nullptr;
  if ( body_token == 43 || cxx_function_record && (cxx_function_record->flags_06 & 4) != 0 )
    cxx_member_initializers();
  if ( (compound_statement(528) & 0x40) == 0 )
  {
    if ( !returns_void && (!cxx_function_record || (cxx_function_record->flags_06 & 4) == 0) )
    {
      statement_kinds_seen |= 0x200u;
      ccm_raw_template_message(str_no_return_value_at_closing_brace_004a7578);
    }
    if ( cxx_function_record && (cxx_function_record->flags_06 & 8) != 0 )
      cxx_finish_destructor_body();
  }
  advance_counter();
  leave_block_scope(0);
  symbol_use_limit_active = 0;
  home_frames_off = 0;
  for ( label_cursor = label_list; label_cursor; label_cursor = *(_DWORD *)label_cursor )
  {
    if ( *(_BYTE *)(label_cursor + 8) == 2 )
      report_error_with_text(str_goto_label_was_not_defined, *(_DWORD *)(label_cursor + 4));
  }
  for ( cursor = local_declaration_head->next; cursor; cursor = cursor->next )
  {
    symbol = cursor;
    if ( cursor->record_class_14 == 114 )
    {
      do
        symbol = *next_parameter_record(&cursor, &cursor);
      while ( symbol->record_class_14 != 115 );
    }
    else if ( symbol->record_class_14 == 96 || symbol->record_class_14 == 97 || symbol->record_class_14 == 102 )
    {
      if ( warning_enabled(opt_19, str_unused_symbol_in_function) && (symbol->flags_08 & 0x40000A) == 0 )
        report_format2_0x1b(str_unused_symbol_in_function, (int)symbol->name_prefix_30, (int)current_function_symbol->name_prefix_30);
      cursor->flags_08 |= 8u;
      if ( (statement_kinds_seen & 0xFFFFFFEF) != 0 || !single_expression_record )
        cursor->flags_08 &= ~2u;
      unlink_internal_symbol_from_hash(cursor);
    }
    else if ( symbol->record_class_14 >= 8 && symbol->record_class_14 <= 95 || symbol->record_class_14 == 100 )
    {
      statement_kinds_seen |= 0x80u;
      cursor->flags_08 |= 8u;
      unlink_internal_symbol_from_hash(cursor);
    }
    else if ( symbol->record_class_14 == 116
           || symbol->record_class_14 == 118
           || symbol->record_class_14 == 120
           || symbol->record_class_14 == 98
           || symbol->record_class_14 == 99
           || symbol->record_class_14 == 103 )
    {
      cursor->flags_08 |= 8u;
      unlink_internal_symbol_from_hash(cursor);
    }
  }
  if ( (statement_kinds_seen & 0xFFFFFFEF) != 0 )
  {
    output = nullptr;
    append_symbol_to_block_list(nullptr, &cxx_inline_fragments);
    append_symbol_to_block_list((SdsNominalRecordCandidate *)output, &cxx_inline_scope_markers);
  }
  else
  {
    if ( !single_expression_record )
      single_expression_record = (SdsNominalRecordCandidate *)make_int_constant(0);
    cxx_store_default_argument(single_expression_record, local_declaration_head, &cxx_inline_fragments, &cxx_inline_scope_markers, 0, 0);
  }
  ++cxx_saved_inline_count;
  if ( use_saved_tokens )
  {
    token_replay_list = nullptr;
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
  qmemcpy(&return_type, saved_return_state, 0x14u);
  current_block_scope = saved_block_scope;
  function_block_scope = saved_function_scope;
  allocation_size = saved_allocation_size;
  registers_taken = saved_registers_taken;
}
