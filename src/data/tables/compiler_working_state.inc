/* Parser and target state allocated for an active compilation. */

static uint32_t allocation_list_head CCM1Q_DATA_AT(allocation_list_head) = 0;
static SdsSourceBinding *ccm1q_cost_head CCM1Q_DATA_AT(ccm1q_cost_head) = 0;
static uint32_t allocation_list_tail CCM1Q_DATA_AT(allocation_list_tail) = 0;
CCM1Q_ZERO_SPAN(4);
static char generated_label_text_buffer[16] CCM1Q_DATA_AT(generated_label_text_buffer) = {0};
static uint32_t internal_label_counter CCM1Q_DATA_AT(internal_label_counter) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t last_action_kind CCM1Q_DATA_AT(last_action_kind) = 0;
static uint32_t last_listing_line_number CCM1Q_DATA_AT(last_listing_line_number) = 0;
static uint8_t diagnostic_context_buffer CCM1Q_DATA_AT(diagnostic_context_buffer) = 0;
CCM1Q_ZERO_SPAN(55);
static char type_text_buffer[56] CCM1Q_DATA_AT(type_text_buffer) = {0};
static SdsStatementJumpList break_jumps_storage CCM1Q_DATA_AT(break_jumps) = {0};
static uint16_t break_scope_depth CCM1Q_DATA_AT(break_scope_depth) = 0;
CCM1Q_ZERO_SPAN(6);
static SdsSwitchParseState switch_parse_storage CCM1Q_DATA_AT(active_switch) = {0};
static SdsStatementJumpList continue_jumps_storage CCM1Q_DATA_AT(continue_jumps) = {0};
static uint16_t continue_scope_depth CCM1Q_DATA_AT(continue_scope_depth) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t switch_default_seen CCM1Q_DATA_AT(switch_default_seen) = 0;
static uint32_t conversion_class_test CCM1Q_DATA_AT(conversion_class_test) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t conversion_best_result_type[8] CCM1Q_DATA_AT(conversion_best_result_type) = {0};
static uint32_t unknown_formal_derivation_initialized_storage CCM1Q_DATA_AT(unknown_formal_derivation_initialized_storage) = 0;
static uint32_t conversion_kind CCM1Q_DATA_AT(conversion_kind) = 0;
static uint8_t conversion_target_type[8] CCM1Q_DATA_AT(conversion_target_type) = {0};
static SdsDerivationEntry *unspecified_formal_derivation CCM1Q_DATA_AT(unspecified_formal_derivation) = 0;
CCM1Q_ZERO_SPAN(4);
static char *header_line_storage[ASSEMBLY_HEADER_LINE_LIMIT] CCM1Q_DATA_AT(header_line_storage) = {0};
static int32_t listing_saved_position_storage CCM1Q_DATA_AT(listing_saved_position_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t physical_source_stream_storage CCM1Q_DATA_AT(physical_source_stream_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static int32_t source_position_stack CCM1Q_DATA_AT(source_position_stack) = 0;
CCM1Q_ZERO_SPAN(4);
static struct {
    SdsListingLineCache line;
    unsigned char operand_text[10 * 50];
} listing_text_storage CCM1Q_DATA_AT(listing_line_cache) = {0};
static uint32_t char_constant_cursor CCM1Q_DATA_AT(char_constant_cursor) = 0;
static uint32_t recording_stream_at_unget_storage CCM1Q_DATA_AT(recording_stream_at_unget_storage) = 0;
static uint32_t char_constant_next_cell CCM1Q_DATA_AT(char_constant_next_cell) = 0;
static uint32_t previous_token_position_storage CCM1Q_DATA_AT(previous_token_position_storage) = 0;
static uint32_t replayed_token_list CCM1Q_DATA_AT(replayed_token_list) = 0;
static uint32_t saved_diagnostic_position CCM1Q_DATA_AT(saved_diagnostic_position) = 0;
CCM1Q_ZERO_SPAN(4);
static ScannerKeyword *keyword_bucket_storage[KEYWORD_BUCKET_COUNT] CCM1Q_DATA_AT(keyword_bucket_storage) = {0};
static SdsScannedTokenText *spare_token CCM1Q_DATA_AT(spare_token) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsTokenBuffer first_token_buffer[2] CCM1Q_DATA_AT(first_token_buffer) = {{0}};
static int32_t phase_start_time CCM1Q_DATA_AT(phase_start_time) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t cxx_inline_recording_stream[20] CCM1Q_DATA_AT(cxx_inline_recording_stream) = {0};
static uint32_t opcode_present CCM1Q_DATA_AT(opcode_present) = 0;
static uint8_t wanted_opcode CCM1Q_DATA_AT(wanted_opcode) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t register_mask_used CCM1Q_DATA_AT(register_mask_used) = 0;
static uint32_t wanted_register_mask CCM1Q_DATA_AT(wanted_register_mask) = 0;
static uint16_t wanted_node_flags CCM1Q_DATA_AT(wanted_node_flags) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t first_flagged_node CCM1Q_DATA_AT(first_flagged_node) = 0;
static SdsExpression *found_register_node CCM1Q_DATA_AT(found_register_node) = 0;
static uint32_t flagged_node_count CCM1Q_DATA_AT(flagged_node_count) = 0;
static uint32_t wanted_register_node_value CCM1Q_DATA_AT(wanted_register_node_value) = 0;
static uint32_t tree_node_count CCM1Q_DATA_AT(tree_node_count) = 0;
static SdsExpression *first_same_expression CCM1Q_DATA_AT(first_same_expression) = 0;
static const SdsExpression *same_expression_target CCM1Q_DATA_AT(same_expression_target) = 0;
static uint32_t same_expression_count CCM1Q_DATA_AT(same_expression_count) = 0;
static int32_t cxx_constructor_initializer_count CCM1Q_DATA_AT(cxx_constructor_initializer_count) = 0;
static uint32_t cxx_constructor_initializer_list CCM1Q_DATA_AT(cxx_constructor_initializer_list) = 0;
static uint8_t cxx_deferred_argument_stream[20] CCM1Q_DATA_AT(cxx_deferred_argument_stream) = {0};
static uint8_t cxx_name_comparison_storage[516] CCM1Q_DATA_AT(cxx_name_comparison_storage) = {0};
static uint32_t cxx_active_class_name_buffer CCM1Q_DATA_AT(cxx_active_class_name_buffer) = 0;
CCM1Q_ZERO_SPAN(4);
static int32_t cxx_lookahead_token_stream[6] CCM1Q_DATA_AT(cxx_lookahead_token_stream) = {0};
static char replay_saved_source_file[1028] CCM1Q_DATA_AT(replay_saved_source_file) = {0};
static uint32_t cxx_lookahead_name_copied CCM1Q_DATA_AT(cxx_lookahead_name_copied) = 0;
static char replay_saved_presumed_file[1032] CCM1Q_DATA_AT(replay_saved_presumed_file) = {0};
static int32_t register_grouping_key_by_class_storage CCM1Q_DATA_AT(register_grouping_key_by_class_storage) = 0;
CCM1Q_ZERO_SPAN(124);
static uint32_t derivation_cache CCM1Q_DATA_AT(derivation_cache) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsDerivationEntry *implicit_derivations_cache_storage CCM1Q_DATA_AT(implicit_derivations_cache) = 0;
CCM1Q_ZERO_SPAN(500);
static uint32_t ccm1q_flow_ordinal CCM1Q_DATA_AT(ccm1q_flow_ordinal) = 0;
static int instruction_rule_mode_storage CCM1Q_DATA_AT(instruction_rule_mode_storage) = 0;
static SdsSourceFlowBlock *dominator_root_tail CCM1Q_DATA_AT(dominator_root_tail) = 0;
static int32_t cxx_parameter_destructor_count CCM1Q_DATA_AT(cxx_parameter_destructor_count) = 0;
static SdsSourceScopeOwner *identity_hash_buckets[SDS_IDENTITY_HASH_CAPACITY] CCM1Q_DATA_AT(identity_hash_buckets) = {0};
static uint32_t float_constants_4 CCM1Q_DATA_AT(float_constants_4) = 0;
static uint32_t float_constants_8 CCM1Q_DATA_AT(float_constants_8) = 0;
static uint32_t unreachable_first_line CCM1Q_DATA_AT(unreachable_first_line) = 0;
static int32_t unreachable_last_line CCM1Q_DATA_AT(unreachable_last_line) = 0;
static uint8_t genblk_cleared_flag CCM1Q_DATA_AT(genblk_cleared_flag) = 0;
CCM1Q_ZERO_SPAN(7);
static SdsEventHandleTable definition_handle_table CCM1Q_DATA_AT(definition_handle_table) = {0};
static SdsEventHandleTable block_handle_chunks CCM1Q_DATA_AT(block_handle_chunks) = {0};
static SdsEventHandleTable lifetime_handle_chunks CCM1Q_DATA_AT(lifetime_handle_chunks) = {0};
static uint32_t owner_ordinal_limit CCM1Q_DATA_AT(owner_ordinal_limit) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsEventHandleTable action_handle_chunks CCM1Q_DATA_AT(action_handle_chunks) = {0};
static SdsEventHandleTable variable_handle_chunks CCM1Q_DATA_AT(variable_handle_chunks) = {0};
static SdsEventHandleTable object_handle_chunks CCM1Q_DATA_AT(object_handle_chunks) = {0};
static int32_t cxx_saved_member_positions CCM1Q_DATA_AT(cxx_saved_member_positions) = 0;
CCM1Q_ZERO_SPAN(60);
static uint32_t cxx_saved_member_replay[5] CCM1Q_DATA_AT(cxx_saved_member_replay) = {0};
static uint32_t cxx_inline_method_static_record CCM1Q_DATA_AT(cxx_inline_method_static_record) = 0;
static SdsSourceFlowBlock *loop_member_worklist CCM1Q_DATA_AT(loop_member_worklist) = 0;
static SdsLoopRecord *last_natural_loop_storage CCM1Q_DATA_AT(last_natural_loop_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsFunctionModeFrame *mode_stack_top CCM1Q_DATA_AT(mode_stack_top) = 0;
static SdsSymbol *name_list_head CCM1Q_DATA_AT(name_list_head) = 0;
static uint8_t current_unit_flag_storage CCM1Q_DATA_AT(current_unit_flag_storage) = 0;
CCM1Q_ZERO_SPAN(3);
static SdsSourceFlowBlock *invariant_analysis_first_block_storage CCM1Q_DATA_AT(invariant_analysis_first_block_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInvariantQueue loop_definitions_worklist_storage CCM1Q_DATA_AT(loop_definitions_worklist_storage) = {0};
static SdsInvariantQueue temporary_invariant_queue_storage CCM1Q_DATA_AT(temporary_invariant_queue_storage) = {0};
static SdsLoopRecord *current_invariant_loop CCM1Q_DATA_AT(current_invariant_loop) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInvariantQueue invariant_queue_storage CCM1Q_DATA_AT(invariant_queue_storage) = {0};
static SdsInvariantQueue invariant_candidate_list CCM1Q_DATA_AT(invariant_candidate_list) = {0};
static SdsLoopRecord *liveness_sweep_block_list_storage CCM1Q_DATA_AT(liveness_sweep_block_list_storage) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t alias_class_owner_sets_storage CCM1Q_DATA_AT(alias_class_owner_sets_storage) = 0;
CCM1Q_ZERO_SPAN(124);
static SdsFlowBlockFilter liveness_block_filter_storage CCM1Q_DATA_AT(liveness_block_filter_storage) = 0;
static SdsSourceFlowBlock *liveness_sweep_header_storage CCM1Q_DATA_AT(liveness_sweep_header_storage) = 0;
static uint8_t member_pointer_helper_function_type_storage[8] CCM1Q_DATA_AT(member_pointer_helper_function_type_storage) = {0};
static int32_t cxx_operator_new_access CCM1Q_DATA_AT(cxx_operator_new_access) = 0;
static uint32_t cxx_operator_new_candidate CCM1Q_DATA_AT(cxx_operator_new_candidate) = 0;
static SdsSymbol *cxx_operator_new_base_path_storage CCM1Q_DATA_AT(cxx_operator_new_base_path) = 0;
static uint32_t cxx_operator_new_lookup_result CCM1Q_DATA_AT(cxx_operator_new_lookup_result) = 0;
static uint8_t vector_delete_type_storage[8] CCM1Q_DATA_AT(vector_delete_type_storage) = {0};
static uint8_t requested_type[8] CCM1Q_DATA_AT(requested_type) = {0};
static uint8_t operator_delete_function_type_storage[8] CCM1Q_DATA_AT(operator_delete_function_type_storage) = {0};
static uint8_t cxx_operator_new_type[8] CCM1Q_DATA_AT(cxx_operator_new_type) = {0};
static uint8_t vector_new_type_storage[8] CCM1Q_DATA_AT(vector_new_type_storage) = {0};
static SdsSourceStatement *current_use_context CCM1Q_DATA_AT(current_use_context) = 0;
static SdsSourceRewriteUse *rewrite_use_free_list CCM1Q_DATA_AT(rewrite_use_free_list) = 0;
static uint32_t cxx_operator_conversion_mask CCM1Q_DATA_AT(cxx_operator_conversion_mask) = 0;
static uint8_t cxx_selected_operator_left_rank CCM1Q_DATA_AT(cxx_selected_operator_left_rank) = 0;
static uint8_t cxx_selected_operator_right_rank CCM1Q_DATA_AT(cxx_selected_operator_right_rank) = 0;
CCM1Q_ZERO_SPAN(2);
static uint32_t cxx_conversion_spelling_diagnosed CCM1Q_DATA_AT(cxx_conversion_spelling_diagnosed) = 0;
CCM1Q_ZERO_SPAN(4);
static char register_substitution_suffix_buffer_storage[256] CCM1Q_DATA_AT(register_substitution_suffix_buffer_storage) = {0};
static char peep_pending_text[256] CCM1Q_DATA_AT(peep_pending_text) = {0};
static char peep_pending_label[256] CCM1Q_DATA_AT(peep_pending_label) = {0};
static char peep_input_line[256] CCM1Q_DATA_AT(peep_input_line) = {0};
static char assembler_options_buffer[52] CCM1Q_DATA_AT(assembler_options_buffer) = {0};
static uint8_t pending_increments_initialized CCM1Q_DATA_AT(pending_increments_initialized) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t pending_address_increments CCM1Q_DATA_AT(pending_address_increments) = 0;
static SdsSourceNeighborChunk *pred_chunk_free_list CCM1Q_DATA_AT(pred_chunk_free_list) = 0;
static uint8_t pushed_back_token[56] CCM1Q_DATA_AT(pushed_back_token) = {0};
static SdsLoopRecord *active_loop_membership_address_storage CCM1Q_DATA_AT(active_loop_membership_address_storage) = 0;
static SdsFlowBlockFilter reaching_definitions_block_filter_storage CCM1Q_DATA_AT(reaching_definitions_block_filter_storage) = 0;
static SdsSourceFlowBlock *current_flow_block CCM1Q_DATA_AT(current_flow_block) = 0;
CCM1Q_ZERO_SPAN(4);

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(allocation_list_head, allocation_list_head, 0)
CCM1Q_DATA_ALIAS(ccm1q_cost_head, ccm1q_cost_head, 0)
CCM1Q_DATA_ALIAS(allocation_list_tail, allocation_list_tail, 0)
CCM1Q_DATA_ALIAS(generated_label_text_buffer, generated_label_text_buffer, 0)
CCM1Q_DATA_ALIAS(internal_label_counter, internal_label_counter, 0)
CCM1Q_DATA_ALIAS(last_action_kind, last_action_kind, 0)
CCM1Q_DATA_ALIAS(last_listing_line_number, last_listing_line_number, 0)
CCM1Q_DATA_ALIAS(diagnostic_context_buffer, diagnostic_context_buffer, 0)
CCM1Q_DATA_ALIAS(type_text_buffer, type_text_buffer, 0)
CCM1Q_DATA_ALIAS(break_jumps, break_jumps, 0)
CCM1Q_DATA_ALIAS(break_block, break_jumps, 4)
CCM1Q_DATA_ALIAS(break_scope_depth, break_scope_depth, 0)
CCM1Q_DATA_ALIAS(active_switch, active_switch, 0)
CCM1Q_DATA_ALIAS(switch_case_unsigned, active_switch, 8)
CCM1Q_DATA_ALIAS(switch_block, active_switch, 12)
CCM1Q_DATA_ALIAS(switch_table, active_switch, 16)
CCM1Q_DATA_ALIAS(switch_value, active_switch, 20)
CCM1Q_DATA_ALIAS(continue_jumps, continue_jumps, 0)
CCM1Q_DATA_ALIAS(continue_block, continue_jumps, 4)
CCM1Q_DATA_ALIAS(continue_scope_depth, continue_scope_depth, 0)
CCM1Q_DATA_ALIAS(switch_default_seen, switch_default_seen, 0)
CCM1Q_DATA_ALIAS(conversion_class_test, conversion_class_test, 0)
CCM1Q_DATA_ALIAS(conversion_best_result_type, conversion_best_result_type, 0)
CCM1Q_DATA_ALIAS(unknown_formal_derivation_initialized, unknown_formal_derivation_initialized_storage, 0)
CCM1Q_DATA_ALIAS(conversion_kind, conversion_kind, 0)
CCM1Q_DATA_ALIAS(conversion_target_type, conversion_target_type, 0)
CCM1Q_DATA_ALIAS(unspecified_formal_derivation, unspecified_formal_derivation, 0)
CCM1Q_DATA_ALIAS(header_lines, header_line_storage, 0)
CCM1Q_DATA_ALIAS(listing_saved_position, listing_saved_position_storage, 0)
CCM1Q_DATA_ALIAS(physical_source_stream, physical_source_stream_storage, 0)
CCM1Q_DATA_ALIAS(source_position_stack, source_position_stack, 0)
CCM1Q_DATA_ALIAS(listing_line_cache, listing_line_cache, 0)
CCM1Q_DATA_ALIAS(operand_text_slots, listing_line_cache, 8)
CCM1Q_DATA_ALIAS(char_constant_cursor, char_constant_cursor, 0)
CCM1Q_DATA_ALIAS(recording_stream_at_unget, recording_stream_at_unget_storage, 0)
CCM1Q_DATA_ALIAS(char_constant_next_cell, char_constant_next_cell, 0)
CCM1Q_DATA_ALIAS(previous_token_position, previous_token_position_storage, 0)
CCM1Q_DATA_ALIAS(replayed_token_list, replayed_token_list, 0)
CCM1Q_DATA_ALIAS(saved_diagnostic_position, saved_diagnostic_position, 0)
CCM1Q_DATA_ALIAS(keyword_buckets, keyword_bucket_storage, 0)
CCM1Q_DATA_ALIAS(spare_token, spare_token, 0)
CCM1Q_DATA_ALIAS(first_token_buffer, first_token_buffer, 0)
CCM1Q_DATA_ALIAS(second_token_buffer, first_token_buffer, 56)
CCM1Q_DATA_ALIAS(phase_start_time, phase_start_time, 0)
CCM1Q_DATA_ALIAS(cxx_inline_recording_stream, cxx_inline_recording_stream, 0)
CCM1Q_DATA_ALIAS(opcode_present, opcode_present, 0)
CCM1Q_DATA_ALIAS(wanted_opcode, wanted_opcode, 0)
CCM1Q_DATA_ALIAS(register_mask_used, register_mask_used, 0)
CCM1Q_DATA_ALIAS(wanted_register_mask, wanted_register_mask, 0)
CCM1Q_DATA_ALIAS(wanted_node_flags, wanted_node_flags, 0)
CCM1Q_DATA_ALIAS(first_flagged_node, first_flagged_node, 0)
CCM1Q_DATA_ALIAS(found_register_node, found_register_node, 0)
CCM1Q_DATA_ALIAS(flagged_node_count, flagged_node_count, 0)
CCM1Q_DATA_ALIAS(wanted_register_node_value, wanted_register_node_value, 0)
CCM1Q_DATA_ALIAS(tree_node_count, tree_node_count, 0)
CCM1Q_DATA_ALIAS(first_same_expression, first_same_expression, 0)
CCM1Q_DATA_ALIAS(same_expression_target, same_expression_target, 0)
CCM1Q_DATA_ALIAS(same_expression_count, same_expression_count, 0)
CCM1Q_DATA_ALIAS(cxx_constructor_initializer_count, cxx_constructor_initializer_count, 0)
CCM1Q_DATA_ALIAS(cxx_constructor_initializer_list, cxx_constructor_initializer_list, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_argument_stream, cxx_deferred_argument_stream, 0)
CCM1Q_DATA_ALIAS(cxx_name_buffer_a, cxx_name_comparison_storage, 4)
CCM1Q_DATA_ALIAS(cxx_name_buffer_b, cxx_name_comparison_storage, 260)
CCM1Q_DATA_ALIAS(cxx_active_class_name_buffer, cxx_active_class_name_buffer, 0)
CCM1Q_DATA_ALIAS(cxx_lookahead_token_stream, cxx_lookahead_token_stream, 0)
CCM1Q_DATA_ALIAS(replay_saved_source_file, replay_saved_source_file, 0)
CCM1Q_DATA_ALIAS(cxx_lookahead_name_copied, cxx_lookahead_name_copied, 0)
CCM1Q_DATA_ALIAS(replay_saved_presumed_file, replay_saved_presumed_file, 0)
CCM1Q_DATA_ALIAS(register_grouping_key_by_class, register_grouping_key_by_class_storage, 0)
CCM1Q_DATA_ALIAS(derivation_cache, derivation_cache, 0)
CCM1Q_DATA_ALIAS(implicit_derivations_cache, implicit_derivations_cache, 0)
CCM1Q_DATA_ALIAS(ccm1q_flow_ordinal, ccm1q_flow_ordinal, 0)
CCM1Q_DATA_ALIAS(instruction_rule_mode, instruction_rule_mode_storage, 0)
CCM1Q_DATA_ALIAS(dominator_root_tail, dominator_root_tail, 0)
CCM1Q_DATA_ALIAS(cxx_parameter_destructor_count, cxx_parameter_destructor_count, 0)
CCM1Q_DATA_ALIAS(expression_identity_buckets, identity_hash_buckets, 0)
CCM1Q_DATA_ALIAS(float_constants_4, float_constants_4, 0)
CCM1Q_DATA_ALIAS(float_constants_8, float_constants_8, 0)
CCM1Q_DATA_ALIAS(unreachable_first_line, unreachable_first_line, 0)
CCM1Q_DATA_ALIAS(unreachable_last_line, unreachable_last_line, 0)
CCM1Q_DATA_ALIAS(genblk_cleared_flag, genblk_cleared_flag, 0)
CCM1Q_DATA_ALIAS(definition_handle_table, definition_handle_table, 0)
CCM1Q_DATA_ALIAS(block_handle_chunks, block_handle_chunks, 0)
CCM1Q_DATA_ALIAS(lifetime_handle_chunks, lifetime_handle_chunks, 0)
CCM1Q_DATA_ALIAS(owner_ordinal_limit, owner_ordinal_limit, 0)
CCM1Q_DATA_ALIAS(action_handle_chunks, action_handle_chunks, 0)
CCM1Q_DATA_ALIAS(variable_handle_chunks, variable_handle_chunks, 0)
CCM1Q_DATA_ALIAS(object_handle_chunks, object_handle_chunks, 0)
CCM1Q_DATA_ALIAS(cxx_saved_member_positions, cxx_saved_member_positions, 0)
CCM1Q_DATA_ALIAS(cxx_saved_member_replay, cxx_saved_member_replay, 0)
CCM1Q_DATA_ALIAS(cxx_inline_method_static_record, cxx_inline_method_static_record, 0)
CCM1Q_DATA_ALIAS(loop_member_worklist, loop_member_worklist, 0)
CCM1Q_DATA_ALIAS(last_natural_loop, last_natural_loop_storage, 0)
CCM1Q_DATA_ALIAS(mode_stack_top, mode_stack_top, 0)
CCM1Q_DATA_ALIAS(name_list_head, name_list_head, 0)
CCM1Q_DATA_ALIAS(current_unit_flag, current_unit_flag_storage, 0)
CCM1Q_DATA_ALIAS(invariant_analysis_first_block, invariant_analysis_first_block_storage, 0)
CCM1Q_DATA_ALIAS(loop_definitions_worklist, loop_definitions_worklist_storage, 0)
CCM1Q_DATA_ALIAS(temporary_invariant_queue, temporary_invariant_queue_storage, 0)
CCM1Q_DATA_ALIAS(current_invariant_loop, current_invariant_loop, 0)
CCM1Q_DATA_ALIAS(invariant_queue, invariant_queue_storage, 0)
CCM1Q_DATA_ALIAS(invariant_candidate_list, invariant_candidate_list, 0)
CCM1Q_DATA_ALIAS(liveness_sweep_block_list, liveness_sweep_block_list_storage, 0)
CCM1Q_DATA_ALIAS(alias_class_owner_sets, alias_class_owner_sets_storage, 0)
CCM1Q_DATA_ALIAS(liveness_block_filter, liveness_block_filter_storage, 0)
CCM1Q_DATA_ALIAS(liveness_sweep_header, liveness_sweep_header_storage, 0)
CCM1Q_DATA_ALIAS(member_pointer_helper_function_type, member_pointer_helper_function_type_storage, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_access, cxx_operator_new_access, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_candidate, cxx_operator_new_candidate, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_base_path, cxx_operator_new_base_path, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_lookup_result, cxx_operator_new_lookup_result, 0)
CCM1Q_DATA_ALIAS(vector_delete_type, vector_delete_type_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_type, requested_type, 0)
CCM1Q_DATA_ALIAS(operator_delete_function_type, operator_delete_function_type_storage, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_type, cxx_operator_new_type, 0)
CCM1Q_DATA_ALIAS(vector_new_type, vector_new_type_storage, 0)
CCM1Q_DATA_ALIAS(current_use_context, current_use_context, 0)
CCM1Q_DATA_ALIAS(rewrite_use_free_list, rewrite_use_free_list, 0)
CCM1Q_DATA_ALIAS(cxx_operator_conversion_mask, cxx_operator_conversion_mask, 0)
CCM1Q_DATA_ALIAS(cxx_selected_operator_left_rank, cxx_selected_operator_left_rank, 0)
CCM1Q_DATA_ALIAS(cxx_selected_operator_right_rank, cxx_selected_operator_right_rank, 0)
CCM1Q_DATA_ALIAS(cxx_conversion_spelling_diagnosed, cxx_conversion_spelling_diagnosed, 0)
CCM1Q_DATA_ALIAS(register_substitution_suffix_buffer, register_substitution_suffix_buffer_storage, 0)
CCM1Q_DATA_ALIAS(peep_pending_text, peep_pending_text, 0)
CCM1Q_DATA_ALIAS(peep_pending_label, peep_pending_label, 0)
CCM1Q_DATA_ALIAS(peep_input_line, peep_input_line, 0)
CCM1Q_DATA_ALIAS(assembler_options_buffer, assembler_options_buffer, 0)
CCM1Q_DATA_ALIAS(pending_increments_initialized, pending_increments_initialized, 0)
CCM1Q_DATA_ALIAS(pending_address_increments, pending_address_increments, 0)
CCM1Q_DATA_ALIAS(pred_chunk_free_list, pred_chunk_free_list, 0)
CCM1Q_DATA_ALIAS(pushed_back_token, pushed_back_token, 0)
CCM1Q_DATA_ALIAS(active_loop_record, active_loop_membership_address_storage, 0)
CCM1Q_DATA_ALIAS(reaching_definitions_block_filter, reaching_definitions_block_filter_storage, 0)
CCM1Q_DATA_ALIAS(current_flow_block, current_flow_block, 0)
