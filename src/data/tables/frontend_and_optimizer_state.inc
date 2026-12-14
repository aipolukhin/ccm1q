/* Frontend, optimizer and symbol state in the shared data area. */

static uint32_t frame_link_bytes CCM1Q_DATA_AT(frame_link_bytes) = 0;
CCM1Q_ZERO_SPAN(12);
static uint32_t register_mask_storage[TARGET_REGISTER_COUNT] CCM1Q_DATA_AT(register_mask_storage) = {0};
CCM1Q_ZERO_SPAN(160);
static uint16_t register_type_class_masks[24] CCM1Q_DATA_AT(register_type_class_masks) = {0};
CCM1Q_ZERO_SPAN(80);
static SdsInstructionRule *register_rules[REGISTER_RULE_LIST_CAPACITY] CCM1Q_DATA_AT(register_rules) = {0};
CCM1Q_ZERO_SPAN(200);
static SdsExpression stack_pointer_node CCM1Q_DATA_AT(stack_pointer_node) = {0};
static SdsExpression base_register_node CCM1Q_DATA_AT(base_register_node) = {0};
static uint32_t scratch_registers CCM1Q_DATA_AT(scratch_registers) = 0;
static uint32_t formal_area_bias CCM1Q_DATA_AT(formal_area_bias) = 0;
static uint32_t interrupt_saved_registers CCM1Q_DATA_AT(interrupt_saved_registers) = 0;
static uint32_t ccm_internal_stack_adjustment CCM1Q_DATA_AT(ccm_internal_stack_adjustment) = 0;
static uint32_t condition_never_code CCM1Q_DATA_AT(condition_never_code) = 0;
CCM1Q_ZERO_SPAN(12);
static SdsExpression frame_pointer_node CCM1Q_DATA_AT(frame_pointer_node) = {0};
static uint32_t function_alignment CCM1Q_DATA_AT(function_alignment) = 0;
CCM1Q_ZERO_SPAN(12);
static SdsExpression second_frame_base_node CCM1Q_DATA_AT(second_frame_base_node) = {0};
static int32_t stack_alignment CCM1Q_DATA_AT(stack_alignment) = 0;
static int32_t branch_always_code CCM1Q_DATA_AT(branch_always_code) = 0;
static uint32_t tail_merged_flag CCM1Q_DATA_AT(tail_merged_flag) = 0;
static uint32_t internal_symbol_tail CCM1Q_DATA_AT(internal_symbol_tail) = 0;
static SdsSymbol * identifier_buckets[256] CCM1Q_DATA_AT(identifier_buckets) = {0};
static uint32_t register_mask_flagged CCM1Q_DATA_AT(register_mask_flagged) = 0;
static SdsScopeEntry *scope_stack_top CCM1Q_DATA_AT(scope_stack_top) = 0;
static uint32_t internal_symbol_head CCM1Q_DATA_AT(internal_symbol_head) = 0;
static uint32_t cxx_class_pending_names CCM1Q_DATA_AT(cxx_class_pending_names) = 0;
static SdsClassLookupState cxx_class_depth CCM1Q_DATA_AT(cxx_class_depth) = {0};
static uint32_t cxx_current_class CCM1Q_DATA_AT(cxx_current_class) = 0;
static uint32_t cxx_base_classes CCM1Q_DATA_AT(cxx_base_classes) = 0;
static uint32_t member_access_current CCM1Q_DATA_AT(member_access_current) = 0;
static uint32_t cxx_base_flags CCM1Q_DATA_AT(cxx_base_flags) = 0;
static uint32_t cxx_destructor_seen CCM1Q_DATA_AT(cxx_destructor_seen) = 0;
static uint32_t cxx_pending_names CCM1Q_DATA_AT(cxx_pending_names) = 0;
static uint32_t cxx_pending_names_count CCM1Q_DATA_AT(cxx_pending_names_count) = 0;
static uint32_t cxx_class_scopes CCM1Q_DATA_AT(cxx_class_scopes) = 0;
CCM1Q_ZERO_SPAN(60);
static uint8_t member_storage_class CCM1Q_DATA_AT(member_storage_class) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t emitted_stack_pop_bytes CCM1Q_DATA_AT(emitted_stack_pop_bytes) = 0;
CCM1Q_ZERO_SPAN(8);
static int32_t pending_stack_pop_bytes CCM1Q_DATA_AT(pending_stack_pop_bytes) = 0;
static int32_t stack_pop_region_begin CCM1Q_DATA_AT(stack_pop_region_begin) = 0;
static int32_t stack_pop_region_end CCM1Q_DATA_AT(stack_pop_region_end) = 0;
static uint32_t requested_stack_pop_bytes CCM1Q_DATA_AT(requested_stack_pop_bytes) = 0;
static uint32_t duplicate_expression_detected_storage CCM1Q_DATA_AT(duplicate_expression_detected_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsTypeHeader right_operand_type CCM1Q_DATA_AT(right_operand_type) = {0};
static char *ccm_fragment_x CCM1Q_DATA_AT(ccm_fragment_x) = 0;
static char *ccm_fragment_y CCM1Q_DATA_AT(ccm_fragment_y) = 0;
static SdsTypeHeader left_operand_type CCM1Q_DATA_AT(left_operand_type) = {0};
static uint8_t use_special_temporary_mode CCM1Q_DATA_AT(use_special_temporary_mode) = 0;
CCM1Q_ZERO_SPAN(15);
static char asm_template_buffer[SDS_TEMPLATE_BUFFER_SIZE] CCM1Q_DATA_AT(asm_template_buffer) = {0};
static char *branch_condition_text CCM1Q_DATA_AT(branch_condition_text) = 0;
static uint8_t ccm_drop_left_fragment CCM1Q_DATA_AT(ccm_drop_left_fragment) = 0;
CCM1Q_ZERO_SPAN(3);
static char *ccm_fragment_z CCM1Q_DATA_AT(ccm_fragment_z) = 0;
static char *token_text_cursor_storage CCM1Q_DATA_AT(token_text_cursor_storage) = 0;
static int32_t token_text_room_storage CCM1Q_DATA_AT(token_text_room_storage) = 0;
static SdsScannedTokenText *current_token_storage CCM1Q_DATA_AT(current_token_storage) = 0;
static uint32_t last_token_text_cell CCM1Q_DATA_AT(last_token_text_cell) = 0;
CCM1Q_ZERO_SPAN(8);
static char token_spill_buffer_storage[252] CCM1Q_DATA_AT(token_spill_buffer_storage) = {0};
static uint32_t using_token_spill_buffer_storage CCM1Q_DATA_AT(using_token_spill_buffer_storage) = 0;
static uint32_t cxx_default_argument_scope_markers CCM1Q_DATA_AT(cxx_default_argument_scope_markers) = 0;
static int32_t default_argument_count CCM1Q_DATA_AT(default_argument_count) = 0;
static uint8_t in_parameter_list CCM1Q_DATA_AT(in_parameter_list) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t cxx_default_argument_fragments CCM1Q_DATA_AT(cxx_default_argument_fragments) = 0;
CCM1Q_ZERO_SPAN(12);
static SdsInstructionRule **parent_rule_storage[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(parent_rule_storage) = {0};
static uint8_t parent_rule_alignment[8] CCM1Q_DATA_AT(parent_rule_alignment) = {0};
static SdsTargetProfile current_target_storage CCM1Q_DATA_AT(current_target_storage) = {0};
static int32_t register_shift_map CCM1Q_DATA_AT(register_shift_map) = 0;
CCM1Q_ZERO_SPAN(92);
static int32_t condition_code_map[M68K_BRANCH_CODE_COUNT] CCM1Q_DATA_AT(condition_code_map) = {0};
static uint8_t drop_region_open CCM1Q_DATA_AT(drop_region_open) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t cxx_suppress_lifetime_inlining CCM1Q_DATA_AT(cxx_suppress_lifetime_inlining) = 0;
CCM1Q_ZERO_SPAN(12);
static int16_t opcode_register_operations[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(opcode_register_operations) = {0};
static uint32_t alignment_floor CCM1Q_DATA_AT(alignment_floor) = 0;
CCM1Q_ZERO_SPAN(8);
static char opcode_class_flags[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(opcode_class_flags) = {0};
static uint8_t opcode_class_alignment[2] CCM1Q_DATA_AT(opcode_class_alignment) = {0};
static uint32_t current_section CCM1Q_DATA_AT(current_section) = 0;
static SdsSymbol *last_statement_symbol CCM1Q_DATA_AT(last_statement_symbol) = 0;
static uint32_t alignment_ceiling CCM1Q_DATA_AT(alignment_ceiling) = 0;
static SdsLoopRecord *loop_roots CCM1Q_DATA_AT(loop_roots) = 0;
static uint32_t cxx_inline_scope_markers CCM1Q_DATA_AT(cxx_inline_scope_markers) = 0;
static uint32_t cxx_inline_fragments CCM1Q_DATA_AT(cxx_inline_fragments) = 0;
static int32_t cxx_saved_inline_count CCM1Q_DATA_AT(cxx_saved_inline_count) = 0;
static uint32_t cxx_inline_owner_records CCM1Q_DATA_AT(cxx_inline_owner_records) = 0;
static uint32_t initializer_pending_count CCM1Q_DATA_AT(initializer_pending_count) = 0;
static uint32_t initializer_not_file_scope CCM1Q_DATA_AT(initializer_not_file_scope) = 0;
static uint32_t initializer_offset CCM1Q_DATA_AT(initializer_offset) = 0;
static uint32_t initializer_symbol CCM1Q_DATA_AT(initializer_symbol) = 0;
static uint32_t initializer_has_code CCM1Q_DATA_AT(initializer_has_code) = 0;
static uint32_t initializer_space_kind CCM1Q_DATA_AT(initializer_space_kind) = 0;
static uint32_t block_set_bits CCM1Q_DATA_AT(block_set_bits) = 0;
static uint32_t membership_set_bits CCM1Q_DATA_AT(membership_set_bits) = 0;
static uint32_t definition_count CCM1Q_DATA_AT(definition_count) = 0;
static uint32_t statement_count CCM1Q_DATA_AT(statement_count) = 0;
static uint32_t membership_count CCM1Q_DATA_AT(membership_count) = 0;
static uint32_t scope_owner_list CCM1Q_DATA_AT(scope_owner_list) = 0;
static uint32_t lifetime_ordinal_count CCM1Q_DATA_AT(lifetime_ordinal_count) = 0;
static uint32_t alias_definition_index_limit_storage CCM1Q_DATA_AT(alias_definition_index_limit_storage) = 0;
static int32_t block_ordinal_count CCM1Q_DATA_AT(block_ordinal_count) = 0;
static uint32_t owner_ordinal_count CCM1Q_DATA_AT(owner_ordinal_count) = 0;
static uint32_t definition_set_bits CCM1Q_DATA_AT(definition_set_bits) = 0;
static SdsStatementAllocationChunk *statement_allocation_chunk_storage
    CCM1Q_DATA_AT(statement_allocation_chunk_storage) = 0;
static SdsSourceFlowBlock *current_block_storage CCM1Q_DATA_AT(current_block) = 0;
static uint32_t unit_block CCM1Q_DATA_AT(unit_block) = 0;
static uint32_t function_call_count CCM1Q_DATA_AT(function_call_count) = 0;
CCM1Q_ZERO_SPAN(8);
static SdsTypeHeader return_type_storage CCM1Q_DATA_AT(return_type) = {0};
static SdsInstructionRule *return_rule_storage CCM1Q_DATA_AT(return_rule) = 0;
static uint32_t return_in_memory CCM1Q_DATA_AT(return_in_memory) = 0;
static uint8_t returns_void CCM1Q_DATA_AT(returns_void) = 0;
static uint8_t returns_plain_int CCM1Q_DATA_AT(returns_plain_int) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t frame_temporary_bytes CCM1Q_DATA_AT(frame_temporary_bytes) = 0;
static SdsExpression *return_location_storage CCM1Q_DATA_AT(return_location) = 0;
static uint32_t ccm_adjusted_negative_constant CCM1Q_DATA_AT(ccm_adjusted_negative_constant) = 0;
static uint8_t shift_registers CCM1Q_DATA_AT(shift_registers) = 0;
static uint8_t frame_pointer_mode CCM1Q_DATA_AT(frame_pointer_mode) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t cxx_static_objects CCM1Q_DATA_AT(cxx_static_objects) = 0;
static SdsSymbol *current_function_symbol_storage
    CCM1Q_DATA_AT(current_function_symbol_storage) = 0;
static uint32_t return_label CCM1Q_DATA_AT(return_label) = 0;
static uint8_t function_type[8] CCM1Q_DATA_AT(function_type) = {0};
static uint32_t stack_directive_emitted CCM1Q_DATA_AT(stack_directive_emitted) = 0;
static uint32_t frame_object_bytes CCM1Q_DATA_AT(frame_object_bytes) = 0;
static uint8_t temporaries_closed CCM1Q_DATA_AT(temporaries_closed) = 0;
static uint8_t no_effect_reported CCM1Q_DATA_AT(no_effect_reported) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t cxx_call_object CCM1Q_DATA_AT(cxx_call_object) = 0;
static uint32_t cxx_call_object_flags CCM1Q_DATA_AT(cxx_call_object_flags) = 0;
static uint32_t symbol_use_limit_message CCM1Q_DATA_AT(symbol_use_limit_message) = 0;
static uint32_t symbol_use_limit_active CCM1Q_DATA_AT(symbol_use_limit_active) = 0;
static uint16_t symbol_use_limit_position CCM1Q_DATA_AT(symbol_use_limit_position) = 0;
static uint8_t no_pointer_scaling CCM1Q_DATA_AT(no_pointer_scaling) = 0;
CCM1Q_ZERO_SPAN(1);
static uint32_t cxx_expression_destructor_records CCM1Q_DATA_AT(cxx_expression_destructor_records) = 0;
static uint32_t cxx_local_static_dtors CCM1Q_DATA_AT(cxx_local_static_dtors) = 0;
static int32_t local_frame_bytes CCM1Q_DATA_AT(local_frame_bytes) = 0;
static uint32_t cxx_parameter_destructors CCM1Q_DATA_AT(cxx_parameter_destructors) = 0;
static uint32_t cxx_nested_expression_depth CCM1Q_DATA_AT(cxx_nested_expression_depth) = 0;
static uint32_t cxx_temporaries_pending CCM1Q_DATA_AT(cxx_temporaries_pending) = 0;
static SdsSourceFlowBlock *dominator_root_head CCM1Q_DATA_AT(dominator_root_head) = 0;
static uint32_t sizeof_result_type CCM1Q_DATA_AT(sizeof_result_type) = 0;
static uint8_t labels_used CCM1Q_DATA_AT(labels_used) = 0;
CCM1Q_ZERO_SPAN(1);
static uint16_t far_call_mode CCM1Q_DATA_AT(far_call_mode) = 0;
static uint16_t object_size_type_width CCM1Q_DATA_AT(object_size_type_width) = 0;
CCM1Q_ZERO_SPAN(2);
static char output_base_name[1026] CCM1Q_DATA_AT(output_base_name) = {0};
static uint8_t include_unit_flag CCM1Q_DATA_AT(include_unit_flag) = 0;
static uint8_t byte_order_flag CCM1Q_DATA_AT(byte_order_flag) = 0;
static uint32_t pointer_difference_type CCM1Q_DATA_AT(pointer_difference_type) = 0;
CCM1Q_ZERO_SPAN(8);
static char normalized_opcode_storage[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(normalized_opcode_storage) = {0};
static uint8_t opcode_storage_padding[2] CCM1Q_DATA_AT(opcode_storage_padding) = {0};
static uint32_t size_type CCM1Q_DATA_AT(size_type) = 0;
static uint16_t data_pointer_width CCM1Q_DATA_AT(data_pointer_width) = 0;
static uint16_t function_pointer_width CCM1Q_DATA_AT(function_pointer_width) = 0;
static uint32_t unit_symbol CCM1Q_DATA_AT(unit_symbol) = 0;
static int16_t type_width_storage[CCM1Q_TYPE_KIND_COUNT] CCM1Q_DATA_AT(type_width_storage) = {0};
static uint32_t ccm1q_flow_head CCM1Q_DATA_AT(ccm1q_flow_head) = 0;
static uint32_t ccm1q_flow_tail CCM1Q_DATA_AT(ccm1q_flow_tail) = 0;
static uint32_t variable_dimension CCM1Q_DATA_AT(variable_dimension) = 0;
static uint32_t cxx_scope_qualifier CCM1Q_DATA_AT(cxx_scope_qualifier) = 0;
static uint8_t cxx_operator_type[8] CCM1Q_DATA_AT(cxx_operator_type) = {0};
CCM1Q_ZERO_SPAN(8);
static SdsClassLookupState name_lookup_cache CCM1Q_DATA_AT(name_lookup_cache) = {0};
static uint32_t cxx_lookup_pending CCM1Q_DATA_AT(cxx_lookup_pending) = 0;
static int32_t cxx_operator_symbol CCM1Q_DATA_AT(cxx_operator_symbol) = 0;
static int32_t cxx_explicit_scope CCM1Q_DATA_AT(cxx_explicit_scope) = 0;
static uint32_t cxx_constructor_initializer CCM1Q_DATA_AT(cxx_constructor_initializer) = 0;
static uint8_t current_storage_class CCM1Q_DATA_AT(current_storage_class) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t cxx_function_record CCM1Q_DATA_AT(cxx_function_record) = 0;
CCM1Q_ZERO_SPAN(4);
static int32_t allocation_size CCM1Q_DATA_AT(allocation_size) = 0;
static int32_t registers_taken CCM1Q_DATA_AT(registers_taken) = 0;
static uint32_t token_recording_stream CCM1Q_DATA_AT(token_recording_stream) = 0;
static uint32_t token_replay_list CCM1Q_DATA_AT(token_replay_list) = 0;
static uint32_t cxx_conflicting_base_path CCM1Q_DATA_AT(cxx_conflicting_base_path) = 0;
static uint32_t local_static_guard_symbol CCM1Q_DATA_AT(local_static_guard_symbol) = 0;
static uint32_t initializer_aggregate CCM1Q_DATA_AT(initializer_aggregate) = 0;
static int32_t cxx_access_flags CCM1Q_DATA_AT(cxx_access_flags) = 0;
static uint32_t cxx_access_class CCM1Q_DATA_AT(cxx_access_class) = 0;
static uint32_t copy_operation_synthesis_state_storage CCM1Q_DATA_AT(copy_operation_synthesis_state_storage) = 0;
static uint32_t ccm_busy_register_mask CCM1Q_DATA_AT(ccm_busy_register_mask) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t backend_operand_text CCM1Q_DATA_AT(backend_operand_text) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t backend_operand_mask CCM1Q_DATA_AT(backend_operand_mask) = 0;
static uint32_t backend_operand_header_words[2] CCM1Q_DATA_AT(backend_operand_header_words) = {0};
static SdsExpression *backend_pending_node CCM1Q_DATA_AT(backend_pending_node) = 0;
static SdsInstructionRule *backend_pending_rule CCM1Q_DATA_AT(backend_pending_rule) = 0;
static SdsMatchScore backend_pending_score CCM1Q_DATA_AT(backend_pending_score) = {0};
static uint32_t conflict_register_mask CCM1Q_DATA_AT(conflict_register_mask) = 0;
CCM1Q_ZERO_SPAN(12);
static char *backend_auxiliary_operand_text CCM1Q_DATA_AT(backend_auxiliary_operand_text) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t backend_auxiliary_operand_mask CCM1Q_DATA_AT(backend_auxiliary_operand_mask) = 0;
CCM1Q_ZERO_SPAN(8);
static SdsExpression *backend_auxiliary_node CCM1Q_DATA_AT(backend_auxiliary_node) = 0;
static SdsInstructionRule *backend_auxiliary_rule CCM1Q_DATA_AT(backend_auxiliary_rule) = 0;
static SdsMatchScore backend_auxiliary_score CCM1Q_DATA_AT(backend_auxiliary_score) = {0};
static uint32_t codegen_expression_root CCM1Q_DATA_AT(codegen_expression_root) = 0;
static uint32_t scratch_registers_used CCM1Q_DATA_AT(scratch_registers_used) = 0;
static uint32_t cxx_user_assignment_operator CCM1Q_DATA_AT(cxx_user_assignment_operator) = 0;
static int diagnostic_position_storage CCM1Q_DATA_AT(diagnostic_position_storage) = 0;
static uint32_t diagnostic_position_alternate CCM1Q_DATA_AT(diagnostic_position_alternate) = 0;
static uint8_t saved_name_known CCM1Q_DATA_AT(saved_name_known) = 0;
static uint8_t presumed_name_known CCM1Q_DATA_AT(presumed_name_known) = 0;
CCM1Q_ZERO_SPAN(10);
static char saved_source_file_name[1040] CCM1Q_DATA_AT(saved_source_file_name) = {0};
static char saved_presumed_name[1026] CCM1Q_DATA_AT(saved_presumed_name) = {0};
static uint8_t position_saved CCM1Q_DATA_AT(position_saved) = 0;
CCM1Q_ZERO_SPAN(1);
static uint32_t token_position CCM1Q_DATA_AT(token_position) = 0;
CCM1Q_ZERO_SPAN(7);
static char identifier_text_guard CCM1Q_DATA_AT(identifier_text_guard) = 0;
static char identifier_text[256] CCM1Q_DATA_AT(identifier_text) = {0};
static const char *active_section_name_storage[REGION_NAME_COUNT + 1] CCM1Q_DATA_AT(active_section_name_storage) = {0};
CCM1Q_ZERO_SPAN(12);
static const char *saved_section_name_storage[REGION_NAME_COUNT + 1] CCM1Q_DATA_AT(saved_section_name_storage) = {0};
CCM1Q_ZERO_SPAN(12);
static OptionsFileHeader options_file_storage CCM1Q_DATA_AT(options_file_storage) = {0};
static int compile_abort_jump[COMPILER_ABORT_WORDS] CCM1Q_DATA_AT(compile_abort_jump) = {0};
static uint8_t home_frames_wanted CCM1Q_DATA_AT(home_frames_wanted) = 0;
CCM1Q_ZERO_SPAN(15);
static uint8_t selected_call_ranks_storage CCM1Q_DATA_AT(selected_call_ranks_storage) = 0;
static uint8_t final_operator_right_rank_storage CCM1Q_DATA_AT(final_operator_right_rank_storage) = 0;
CCM1Q_ZERO_SPAN(66);
static uint32_t home_frames_off CCM1Q_DATA_AT(home_frames_off) = 0;
CCM1Q_ZERO_SPAN(8);
static int16_t scope_initializer_counts[64] CCM1Q_DATA_AT(scope_initializer_counts) = {0};
static uint32_t statement_kinds_seen CCM1Q_DATA_AT(statement_kinds_seen) = 0;
static uint32_t single_expression_record CCM1Q_DATA_AT(single_expression_record) = 0;
static struct SdsGotoLabel *label_list CCM1Q_DATA_AT(label_list) = 0;
CCM1Q_ZERO_SPAN(4);
static int16_t scope_frame_bytes[64] CCM1Q_DATA_AT(scope_frame_bytes) = {0};
static uint32_t block_nesting_depth CCM1Q_DATA_AT(block_nesting_depth) = 0;
static uint32_t diagnostic_function_symbol CCM1Q_DATA_AT(diagnostic_function_symbol) = 0;
static SdsBlockScope *current_block_scope CCM1Q_DATA_AT(current_block_scope) = 0;
static uint8_t has_inline_asm CCM1Q_DATA_AT(has_inline_asm) = 0;
CCM1Q_ZERO_SPAN(3);
static SdsBlockScope *function_block_scope CCM1Q_DATA_AT(function_block_scope) = 0;
static uint32_t const_assignment_allowed CCM1Q_DATA_AT(const_assignment_allowed) = 0;
static uint8_t console_escape_key_storage CCM1Q_DATA_AT(console_escape_key_storage) = 0;
static uint8_t console_cancel_key_storage CCM1Q_DATA_AT(console_cancel_key_storage) = 0;
static uint8_t console_backspace_key_storage CCM1Q_DATA_AT(console_backspace_key_storage) = 0;
CCM1Q_ZERO_SPAN(1);
static uint32_t member_pointer_index CCM1Q_DATA_AT(member_pointer_index) = 0;
static uint8_t string_numeric_escape_storage CCM1Q_DATA_AT(string_numeric_escape_storage) = 0;
static uint8_t string_escape_overflow_storage CCM1Q_DATA_AT(string_escape_overflow_storage) = 0;
static uint8_t char_constant_quote CCM1Q_DATA_AT(char_constant_quote) = 0;
CCM1Q_ZERO_SPAN(1);
static uint32_t string_escape_start_storage CCM1Q_DATA_AT(string_escape_start_storage) = 0;
CCM1Q_ZERO_SPAN(8);
static char diagnostic_location[512] CCM1Q_DATA_AT(diagnostic_location) = {0};
static char diagnostic_message[512] CCM1Q_DATA_AT(diagnostic_message) = {0};
static uint32_t release_banner_hook CCM1Q_DATA_AT(release_banner_hook) = 0;
static uint32_t release_notice_second CCM1Q_DATA_AT(release_notice_second) = 0;
static uint32_t release_notice_first CCM1Q_DATA_AT(release_notice_first) = 0;
static uint32_t release_notice_fourth CCM1Q_DATA_AT(release_notice_fourth) = 0;
static uint32_t release_notice_third CCM1Q_DATA_AT(release_notice_third) = 0;
static uint8_t hex_overflow CCM1Q_DATA_AT(hex_overflow) = 0;
CCM1Q_ZERO_SPAN(11);
static char ccm_digit_values[256] CCM1Q_DATA_AT(ccm_digit_values) = {0};
static uint32_t poll_break_counter CCM1Q_DATA_AT(poll_break_counter) = 0;
static uint32_t crt_heap CCM1Q_DATA_AT(crt_heap) = 0;
CCM1Q_ZERO_SPAN(264);
static uint32_t u_number CCM1Q_DATA_AT(u_number) = 0;
static uint32_t crt_command_line CCM1Q_DATA_AT(crt_command_line) = 0;
static uint32_t crt_exit_callbacks_end CCM1Q_DATA_AT(crt_exit_callbacks_end) = 0;
static uint32_t crt_exit_callbacks CCM1Q_DATA_AT(crt_exit_callbacks) = 0;
static uint32_t crt_optional_initializer CCM1Q_DATA_AT(crt_optional_initializer) = 0;
static uint32_t windows_streams CCM1Q_DATA_AT(windows_streams) = 0;
CCM1Q_ZERO_SPAN(8);
static uint8_t pager_stream_buffer[4096] CCM1Q_DATA_AT(pager_stream_buffer) = {0};
static uint32_t count CCM1Q_DATA_AT(count) = 0;

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(frame_link_bytes, frame_link_bytes, 0)
CCM1Q_DATA_ALIAS(register_masks, register_mask_storage, 0)
CCM1Q_DATA_ALIAS(register_type_class_masks, register_type_class_masks, 0)
CCM1Q_DATA_ALIAS(register_rules, register_rules, 0)
CCM1Q_DATA_ALIAS(stack_pointer_node, stack_pointer_node, 0)
CCM1Q_DATA_ALIAS(stack_pointer_register, stack_pointer_node, 28)
CCM1Q_DATA_ALIAS(base_register_node, base_register_node, 0)
CCM1Q_DATA_ALIAS(third_frame_register, base_register_node, 28)
CCM1Q_DATA_ALIAS(scratch_registers, scratch_registers, 0)
CCM1Q_DATA_ALIAS(formal_area_bias, formal_area_bias, 0)
CCM1Q_DATA_ALIAS(interrupt_saved_registers, interrupt_saved_registers, 0)
CCM1Q_DATA_ALIAS(ccm_internal_stack_adjustment, ccm_internal_stack_adjustment, 0)
CCM1Q_DATA_ALIAS(condition_never_code, condition_never_code, 0)
CCM1Q_DATA_ALIAS(frame_pointer_node, frame_pointer_node, 0)
CCM1Q_DATA_ALIAS(frame_register, frame_pointer_node, 28)
CCM1Q_DATA_ALIAS(function_alignment, function_alignment, 0)
CCM1Q_DATA_ALIAS(second_frame_base_node, second_frame_base_node, 0)
CCM1Q_DATA_ALIAS(second_frame_register, second_frame_base_node, 28)
CCM1Q_DATA_ALIAS(stack_alignment, stack_alignment, 0)
CCM1Q_DATA_ALIAS(branch_always_code, branch_always_code, 0)
CCM1Q_DATA_ALIAS(tail_merged_flag, tail_merged_flag, 0)
CCM1Q_DATA_ALIAS(internal_symbol_tail, internal_symbol_tail, 0)
CCM1Q_DATA_ALIAS(identifier_buckets, identifier_buckets, 0)
CCM1Q_DATA_ALIAS(register_mask_flagged, register_mask_flagged, 0)
CCM1Q_DATA_ALIAS(scope_stack_top, scope_stack_top, 0)
CCM1Q_DATA_ALIAS(internal_symbol_head, internal_symbol_head, 0)
CCM1Q_DATA_ALIAS(cxx_class_pending_names, cxx_class_pending_names, 0)
CCM1Q_DATA_ALIAS(cxx_class_depth, cxx_class_depth, 0)
CCM1Q_DATA_ALIAS(cxx_class_stack, cxx_class_depth, 4)
CCM1Q_DATA_ALIAS(cxx_current_class, cxx_current_class, 0)
CCM1Q_DATA_ALIAS(cxx_base_classes, cxx_base_classes, 0)
CCM1Q_DATA_ALIAS(member_access_current, member_access_current, 0)
CCM1Q_DATA_ALIAS(cxx_base_flags, cxx_base_flags, 0)
CCM1Q_DATA_ALIAS(cxx_destructor_seen, cxx_destructor_seen, 0)
CCM1Q_DATA_ALIAS(cxx_pending_names, cxx_pending_names, 0)
CCM1Q_DATA_ALIAS(cxx_pending_names_count, cxx_pending_names_count, 0)
CCM1Q_DATA_ALIAS(cxx_class_scopes, cxx_class_scopes, 0)
CCM1Q_DATA_ALIAS(member_storage_class, member_storage_class, 0)
CCM1Q_DATA_ALIAS(emitted_stack_pop_bytes, emitted_stack_pop_bytes, 0)
CCM1Q_DATA_ALIAS(pending_stack_pop_bytes, pending_stack_pop_bytes, 0)
CCM1Q_DATA_ALIAS(stack_pop_region_begin, stack_pop_region_begin, 0)
CCM1Q_DATA_ALIAS(stack_pop_region_end, stack_pop_region_end, 0)
CCM1Q_DATA_ALIAS(requested_stack_pop_bytes, requested_stack_pop_bytes, 0)
CCM1Q_DATA_ALIAS(duplicate_expression_detected, duplicate_expression_detected_storage, 0)
CCM1Q_DATA_ALIAS(right_operand_type, right_operand_type, 0)
CCM1Q_DATA_ALIAS(ccm_fragment_x, ccm_fragment_x, 0)
CCM1Q_DATA_ALIAS(ccm_fragment_y, ccm_fragment_y, 0)
CCM1Q_DATA_ALIAS(left_operand_type, left_operand_type, 0)
CCM1Q_DATA_ALIAS(ccm_special_temporary_mode, use_special_temporary_mode, 0)
CCM1Q_DATA_ALIAS(asm_template_buffer, asm_template_buffer, 0)
CCM1Q_DATA_ALIAS(branch_condition_text, branch_condition_text, 0)
CCM1Q_DATA_ALIAS(ccm_drop_left_fragment, ccm_drop_left_fragment, 0)
CCM1Q_DATA_ALIAS(ccm_fragment_z, ccm_fragment_z, 0)
CCM1Q_DATA_ALIAS(token_text_cursor, token_text_cursor_storage, 0)
CCM1Q_DATA_ALIAS(token_text_room, token_text_room_storage, 0)
CCM1Q_DATA_ALIAS(current_token, current_token_storage, 0)
CCM1Q_DATA_ALIAS(last_token_text_cell, last_token_text_cell, 0)
CCM1Q_DATA_ALIAS(token_spill_buffer, token_spill_buffer_storage, 0)
CCM1Q_DATA_ALIAS(using_token_spill_buffer, using_token_spill_buffer_storage, 0)
CCM1Q_DATA_ALIAS(cxx_default_argument_scope_markers, cxx_default_argument_scope_markers, 0)
CCM1Q_DATA_ALIAS(default_argument_count, default_argument_count, 0)
CCM1Q_DATA_ALIAS(in_parameter_list, in_parameter_list, 0)
CCM1Q_DATA_ALIAS(cxx_default_argument_fragments, cxx_default_argument_fragments, 0)
CCM1Q_DATA_ALIAS(backend_parent_rules_by_opcode, parent_rule_storage, 0)
CCM1Q_DATA_ALIAS(target_profile, current_target_storage, 0)
CCM1Q_DATA_ALIAS(register_shift_map, register_shift_map, 0)
CCM1Q_DATA_ALIAS(condition_code_map, condition_code_map, 0)
CCM1Q_DATA_ALIAS(drop_region_open, drop_region_open, 0)
CCM1Q_DATA_ALIAS(cxx_suppress_lifetime_inlining, cxx_suppress_lifetime_inlining, 0)
CCM1Q_DATA_ALIAS(backend_opcode_register_classes, opcode_register_operations, 0)
CCM1Q_DATA_ALIAS(alignment_floor, alignment_floor, 0)
CCM1Q_DATA_ALIAS(backend_opcode_class_flags, opcode_class_flags, 0)
CCM1Q_DATA_ALIAS(current_section, current_section, 0)
CCM1Q_DATA_ALIAS(last_statement_symbol, last_statement_symbol, 0)
CCM1Q_DATA_ALIAS(alignment_ceiling, alignment_ceiling, 0)
CCM1Q_DATA_ALIAS(loop_roots, loop_roots, 0)
CCM1Q_DATA_ALIAS(cxx_inline_scope_markers, cxx_inline_scope_markers, 0)
CCM1Q_DATA_ALIAS(cxx_inline_fragments, cxx_inline_fragments, 0)
CCM1Q_DATA_ALIAS(cxx_saved_inline_count, cxx_saved_inline_count, 0)
CCM1Q_DATA_ALIAS(cxx_inline_owner_records, cxx_inline_owner_records, 0)
CCM1Q_DATA_ALIAS(initializer_pending_count, initializer_pending_count, 0)
CCM1Q_DATA_ALIAS(initializer_not_file_scope, initializer_not_file_scope, 0)
CCM1Q_DATA_ALIAS(initializer_offset, initializer_offset, 0)
CCM1Q_DATA_ALIAS(initializer_symbol, initializer_symbol, 0)
CCM1Q_DATA_ALIAS(initializer_has_code, initializer_has_code, 0)
CCM1Q_DATA_ALIAS(initializer_space_kind, initializer_space_kind, 0)
CCM1Q_DATA_ALIAS(block_set_bits, block_set_bits, 0)
CCM1Q_DATA_ALIAS(membership_set_bits, membership_set_bits, 0)
CCM1Q_DATA_ALIAS(definition_count, definition_count, 0)
CCM1Q_DATA_ALIAS(statement_count, statement_count, 0)
CCM1Q_DATA_ALIAS(membership_count, membership_count, 0)
CCM1Q_DATA_ALIAS(scope_owner_list, scope_owner_list, 0)
CCM1Q_DATA_ALIAS(lifetime_ordinal_count, lifetime_ordinal_count, 0)
CCM1Q_DATA_ALIAS(alias_definition_index_limit, alias_definition_index_limit_storage, 0)
CCM1Q_DATA_ALIAS(block_ordinal_count, block_ordinal_count, 0)
CCM1Q_DATA_ALIAS(owner_ordinal_count, owner_ordinal_count, 0)
CCM1Q_DATA_ALIAS(definition_set_bits, definition_set_bits, 0)
CCM1Q_DATA_ALIAS(statement_allocation_chunks, statement_allocation_chunk_storage, 0)
CCM1Q_DATA_ALIAS(current_block, current_block, 0)
CCM1Q_DATA_ALIAS(unit_block, unit_block, 0)
CCM1Q_DATA_ALIAS(function_call_count, function_call_count, 0)
CCM1Q_DATA_ALIAS(return_type, return_type, 0)
CCM1Q_DATA_ALIAS(return_rule, return_rule, 0)
CCM1Q_DATA_ALIAS(return_in_memory, return_in_memory, 0)
CCM1Q_DATA_ALIAS(returns_void, returns_void, 0)
CCM1Q_DATA_ALIAS(returns_plain_int, returns_plain_int, 0)
CCM1Q_DATA_ALIAS(frame_temporary_bytes, frame_temporary_bytes, 0)
CCM1Q_DATA_ALIAS(return_location, return_location, 0)
CCM1Q_DATA_ALIAS(ccm_adjusted_negative_constant, ccm_adjusted_negative_constant, 0)
CCM1Q_DATA_ALIAS(shift_registers, shift_registers, 0)
CCM1Q_DATA_ALIAS(frame_pointer_mode, frame_pointer_mode, 0)
CCM1Q_DATA_ALIAS(cxx_static_objects, cxx_static_objects, 0)
CCM1Q_DATA_ALIAS(current_function_symbol, current_function_symbol_storage, 0)
CCM1Q_DATA_ALIAS(return_label, return_label, 0)
CCM1Q_DATA_ALIAS(function_type, function_type, 0)
CCM1Q_DATA_ALIAS(stack_directive_emitted, stack_directive_emitted, 0)
CCM1Q_DATA_ALIAS(frame_object_bytes, frame_object_bytes, 0)
CCM1Q_DATA_ALIAS(temporaries_closed, temporaries_closed, 0)
CCM1Q_DATA_ALIAS(no_effect_reported, no_effect_reported, 0)
CCM1Q_DATA_ALIAS(cxx_call_object, cxx_call_object, 0)
CCM1Q_DATA_ALIAS(cxx_call_object_flags, cxx_call_object_flags, 0)
CCM1Q_DATA_ALIAS(symbol_use_limit_message, symbol_use_limit_message, 0)
CCM1Q_DATA_ALIAS(symbol_use_limit_active, symbol_use_limit_active, 0)
CCM1Q_DATA_ALIAS(symbol_use_limit_position, symbol_use_limit_position, 0)
CCM1Q_DATA_ALIAS(no_pointer_scaling, no_pointer_scaling, 0)
CCM1Q_DATA_ALIAS(cxx_expression_destructor_records, cxx_expression_destructor_records, 0)
CCM1Q_DATA_ALIAS(cxx_local_static_dtors, cxx_local_static_dtors, 0)
CCM1Q_DATA_ALIAS(local_frame_bytes, local_frame_bytes, 0)
CCM1Q_DATA_ALIAS(cxx_parameter_destructors, cxx_parameter_destructors, 0)
CCM1Q_DATA_ALIAS(cxx_nested_expression_depth, cxx_nested_expression_depth, 0)
CCM1Q_DATA_ALIAS(cxx_temporaries_pending, cxx_temporaries_pending, 0)
CCM1Q_DATA_ALIAS(dominator_root_head, dominator_root_head, 0)
CCM1Q_DATA_ALIAS(sizeof_result_type, sizeof_result_type, 0)
CCM1Q_DATA_ALIAS(labels_used, labels_used, 0)
CCM1Q_DATA_ALIAS(far_call_mode, far_call_mode, 0)
CCM1Q_DATA_ALIAS(object_size_type_width, object_size_type_width, 0)
CCM1Q_DATA_ALIAS(output_base_name, output_base_name, 0)
CCM1Q_DATA_ALIAS(include_unit_flag, include_unit_flag, 0)
CCM1Q_DATA_ALIAS(byte_order_flag, byte_order_flag, 0)
CCM1Q_DATA_ALIAS(pointer_difference_type, pointer_difference_type, 0)
CCM1Q_DATA_ALIAS(backend_normalized_opcodes, normalized_opcode_storage, 0)
CCM1Q_DATA_ALIAS(size_type, size_type, 0)
CCM1Q_DATA_ALIAS(data_pointer_width, data_pointer_width, 0)
CCM1Q_DATA_ALIAS(function_pointer_width, function_pointer_width, 0)
CCM1Q_DATA_ALIAS(unit_symbol, unit_symbol, 0)
CCM1Q_DATA_ALIAS(ccm_type_widths, type_width_storage, 0)
CCM1Q_DATA_ALIAS(char_type_width, type_width_storage, 4)
CCM1Q_DATA_ALIAS(short_type_width, type_width_storage, 6)
CCM1Q_DATA_ALIAS(int_type_width, type_width_storage, 8)
CCM1Q_DATA_ALIAS(long_type_width, type_width_storage, 10)
CCM1Q_DATA_ALIAS(float_type_width, type_width_storage, 12)
CCM1Q_DATA_ALIAS(double_type_width, type_width_storage, 14)
CCM1Q_DATA_ALIAS(long_double_type_width, type_width_storage, 16)
CCM1Q_DATA_ALIAS(ccm1q_flow_head, ccm1q_flow_head, 0)
CCM1Q_DATA_ALIAS(ccm1q_flow_tail, ccm1q_flow_tail, 0)
CCM1Q_DATA_ALIAS(variable_dimension, variable_dimension, 0)
CCM1Q_DATA_ALIAS(cxx_scope_qualifier, cxx_scope_qualifier, 0)
CCM1Q_DATA_ALIAS(cxx_operator_type, cxx_operator_type, 0)
CCM1Q_DATA_ALIAS(name_lookup_cache, name_lookup_cache, 0)
CCM1Q_DATA_ALIAS(cxx_lookup_pending, cxx_lookup_pending, 0)
CCM1Q_DATA_ALIAS(cxx_operator_symbol, cxx_operator_symbol, 0)
CCM1Q_DATA_ALIAS(cxx_explicit_scope, cxx_explicit_scope, 0)
CCM1Q_DATA_ALIAS(cxx_constructor_initializer, cxx_constructor_initializer, 0)
CCM1Q_DATA_ALIAS(current_storage_class, current_storage_class, 0)
CCM1Q_DATA_ALIAS(cxx_function_record, cxx_function_record, 0)
CCM1Q_DATA_ALIAS(allocation_size, allocation_size, 0)
CCM1Q_DATA_ALIAS(registers_taken, registers_taken, 0)
CCM1Q_DATA_ALIAS(token_recording_stream, token_recording_stream, 0)
CCM1Q_DATA_ALIAS(token_replay_list, token_replay_list, 0)
CCM1Q_DATA_ALIAS(cxx_conflicting_base_path, cxx_conflicting_base_path, 0)
CCM1Q_DATA_ALIAS(local_static_guard_symbol, local_static_guard_symbol, 0)
CCM1Q_DATA_ALIAS(initializer_aggregate, initializer_aggregate, 0)
CCM1Q_DATA_ALIAS(cxx_access_flags, cxx_access_flags, 0)
CCM1Q_DATA_ALIAS(cxx_access_class, cxx_access_class, 0)
CCM1Q_DATA_ALIAS(copy_operation_synthesis_state, copy_operation_synthesis_state_storage, 0)
CCM1Q_DATA_ALIAS(ccm_busy_register_mask, ccm_busy_register_mask, 0)
CCM1Q_DATA_ALIAS(backend_operand_text, backend_operand_text, 0)
CCM1Q_DATA_ALIAS(backend_operand_mask, backend_operand_mask, 0)
CCM1Q_DATA_ALIAS(backend_operand_header_words, backend_operand_header_words, 0)
CCM1Q_DATA_ALIAS(backend_pending_node, backend_pending_node, 0)
CCM1Q_DATA_ALIAS(backend_pending_rule, backend_pending_rule, 0)
CCM1Q_DATA_ALIAS(backend_pending_score, backend_pending_score, 0)
CCM1Q_DATA_ALIAS(conflict_register_mask, conflict_register_mask, 0)
CCM1Q_DATA_ALIAS(backend_auxiliary_operand_text, backend_auxiliary_operand_text, 0)
CCM1Q_DATA_ALIAS(backend_auxiliary_operand_mask, backend_auxiliary_operand_mask, 0)
CCM1Q_DATA_ALIAS(backend_auxiliary_node, backend_auxiliary_node, 0)
CCM1Q_DATA_ALIAS(backend_auxiliary_rule, backend_auxiliary_rule, 0)
CCM1Q_DATA_ALIAS(backend_auxiliary_score, backend_auxiliary_score, 0)
CCM1Q_DATA_ALIAS(codegen_expression_root, codegen_expression_root, 0)
CCM1Q_DATA_ALIAS(scratch_registers_used, scratch_registers_used, 0)
CCM1Q_DATA_ALIAS(cxx_user_assignment_operator, cxx_user_assignment_operator, 0)
CCM1Q_DATA_ALIAS(diagnostic_position, diagnostic_position_storage, 0)
CCM1Q_DATA_ALIAS(diagnostic_position_alternate, diagnostic_position_alternate, 0)
CCM1Q_DATA_ALIAS(saved_name_known, saved_name_known, 0)
CCM1Q_DATA_ALIAS(presumed_name_known, presumed_name_known, 0)
CCM1Q_DATA_ALIAS(saved_source_file_name, saved_source_file_name, 0)
CCM1Q_DATA_ALIAS(saved_presumed_name, saved_presumed_name, 0)
CCM1Q_DATA_ALIAS(position_saved, position_saved, 0)
CCM1Q_DATA_ALIAS(token_position, token_position, 0)
CCM1Q_DATA_ALIAS(identifier_text_guard, identifier_text_guard, 0)
CCM1Q_DATA_ALIAS(identifier_text, identifier_text, 0)
CCM1Q_DATA_ALIAS(identifier_text_second, identifier_text, 1)
CCM1Q_DATA_ALIAS(section_names, active_section_name_storage, 0)
CCM1Q_DATA_ALIAS(saved_section_names, saved_section_name_storage, 0)
CCM1Q_DATA_ALIAS(compiler_options, options_file_storage, 0)
CCM1Q_DATA_ALIAS(compile_abort_jump, compile_abort_jump, 0)
CCM1Q_DATA_ALIAS(home_frames_wanted, home_frames_wanted, 0)
CCM1Q_DATA_ALIAS(selected_call_ranks, selected_call_ranks_storage, 0)
CCM1Q_DATA_ALIAS(final_operator_right_rank, final_operator_right_rank_storage, 0)
CCM1Q_DATA_ALIAS(home_frames_off, home_frames_off, 0)
CCM1Q_DATA_ALIAS(scope_initializer_counts, scope_initializer_counts, 0)
CCM1Q_DATA_ALIAS(statement_kinds_seen, statement_kinds_seen, 0)
CCM1Q_DATA_ALIAS(single_expression_record, single_expression_record, 0)
CCM1Q_DATA_ALIAS(label_list, label_list, 0)
CCM1Q_DATA_ALIAS(scope_frame_bytes, scope_frame_bytes, 0)
CCM1Q_DATA_ALIAS(block_nesting_depth, block_nesting_depth, 0)
CCM1Q_DATA_ALIAS(diagnostic_function_symbol, diagnostic_function_symbol, 0)
CCM1Q_DATA_ALIAS(current_block_scope, current_block_scope, 0)
CCM1Q_DATA_ALIAS(has_inline_asm, has_inline_asm, 0)
CCM1Q_DATA_ALIAS(function_block_scope, function_block_scope, 0)
CCM1Q_DATA_ALIAS(const_assignment_allowed, const_assignment_allowed, 0)
CCM1Q_DATA_ALIAS(console_escape_key, console_escape_key_storage, 0)
CCM1Q_DATA_ALIAS(console_cancel_key, console_cancel_key_storage, 0)
CCM1Q_DATA_ALIAS(console_backspace_key, console_backspace_key_storage, 0)
CCM1Q_DATA_ALIAS(member_pointer_index, member_pointer_index, 0)
CCM1Q_DATA_ALIAS(string_numeric_escape, string_numeric_escape_storage, 0)
CCM1Q_DATA_ALIAS(string_escape_overflow, string_escape_overflow_storage, 0)
CCM1Q_DATA_ALIAS(char_constant_quote, char_constant_quote, 0)
CCM1Q_DATA_ALIAS(string_escape_start, string_escape_start_storage, 0)
CCM1Q_DATA_ALIAS(diagnostic_location, diagnostic_location, 0)
CCM1Q_DATA_ALIAS(diagnostic_message, diagnostic_message, 0)
CCM1Q_DATA_ALIAS(release_banner_hook, release_banner_hook, 0)
CCM1Q_DATA_ALIAS(release_notice_second, release_notice_second, 0)
CCM1Q_DATA_ALIAS(release_notice_first, release_notice_first, 0)
CCM1Q_DATA_ALIAS(release_notice_fourth, release_notice_fourth, 0)
CCM1Q_DATA_ALIAS(release_notice_third, release_notice_third, 0)
CCM1Q_DATA_ALIAS(hex_overflow, hex_overflow, 0)
CCM1Q_DATA_ALIAS(ccm_digit_values, ccm_digit_values, 0)
CCM1Q_DATA_ALIAS(poll_break_counter, poll_break_counter, 0)
CCM1Q_DATA_ALIAS(native_heap, crt_heap, 0)
CCM1Q_DATA_ALIAS(descriptor_limit, u_number, 0)
CCM1Q_DATA_ALIAS(crt_command_line, crt_command_line, 0)
CCM1Q_DATA_ALIAS(crt_exit_callbacks_end, crt_exit_callbacks_end, 0)
CCM1Q_DATA_ALIAS(crt_exit_callbacks, crt_exit_callbacks, 0)
CCM1Q_DATA_ALIAS(crt_optional_initializer, crt_optional_initializer, 0)
CCM1Q_DATA_ALIAS(windows_streams, windows_streams, 0)
CCM1Q_DATA_ALIAS(pager_stream_buffer_data, pager_stream_buffer, 0)
CCM1Q_DATA_ALIAS(crt_stream_count, count, 0)
