/* Instruction selection and assembly output state. */

static SdsExpression *ccm_current_node CCM1Q_DATA_AT(ccm_current_node) = 0;
static SdsInstructionRule *ccm_current_rule CCM1Q_DATA_AT(ccm_current_rule) = 0;
static int32_t ccm_internal_name_ids CCM1Q_DATA_AT(ccm_internal_name_ids) = 0;
static uint32_t rule_output_scratch[3] CCM1Q_DATA_AT(rule_output_scratch) = {0};
static uint8_t ccm_special_temporary_selected CCM1Q_DATA_AT(ccm_special_temporary_selected) = 0;
CCM1Q_ZERO_SPAN(7);
static uint8_t rputs_forward_text[2048] CCM1Q_DATA_AT(rputs_forward_text) = {0};
static uint32_t ccm_left_operand CCM1Q_DATA_AT(ccm_left_operand) = 0;
CCM1Q_ZERO_SPAN(4);
static char rputs_pending[1024] CCM1Q_DATA_AT(rputs_pending) = {0};
static char *asm_template_cursor CCM1Q_DATA_AT(asm_template_cursor) = 0;
static uint32_t ccm_temporary_count CCM1Q_DATA_AT(ccm_temporary_count) = 0;
static SdsInstructionRule **ccm_selected_temporaries CCM1Q_DATA_AT(ccm_selected_temporaries) = 0;
static uint32_t ccm_right_operand CCM1Q_DATA_AT(ccm_right_operand) = 0;
CCM1Q_ZERO_SPAN(8);
static uint8_t float_operand_text CCM1Q_DATA_AT(float_operand_text) = 0;
static char float_operand_digits[23] CCM1Q_DATA_AT(float_operand_digits) = {0};
static char rule_kind_hex_buffer_storage[24] CCM1Q_DATA_AT(rule_kind_hex_buffer_storage) = {0};
static char second_hex_text_buffer_storage[24] CCM1Q_DATA_AT(second_hex_text_buffer_storage) = {0};
static char first_hex_text_buffer_storage[24] CCM1Q_DATA_AT(first_hex_text_buffer_storage) = {0};
static char operator_hex_buffer_storage[24] CCM1Q_DATA_AT(operator_hex_buffer_storage) = {0};
static char third_hex_text_buffer_storage[24] CCM1Q_DATA_AT(third_hex_text_buffer_storage) = {0};
static uint32_t subexpression_item CCM1Q_DATA_AT(subexpression_item) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t subexpression_head CCM1Q_DATA_AT(subexpression_head) = 0;
static uint32_t subexpression_candidates CCM1Q_DATA_AT(subexpression_candidates) = 0;
static uint8_t unit_mode CCM1Q_DATA_AT(unit_mode) = 0;
static uint8_t current_mode CCM1Q_DATA_AT(current_mode) = 0;
static uint8_t pending_mode_flag CCM1Q_DATA_AT(pending_mode_flag) = 0;
CCM1Q_ZERO_SPAN(5);
static uint32_t saved_register_bytes CCM1Q_DATA_AT(saved_register_bytes) = 0;
static int16_t scope_number CCM1Q_DATA_AT(scope_number) = 0;
CCM1Q_ZERO_SPAN(2);
static char object_mode_stack CCM1Q_DATA_AT(object_mode_stack) = 0;
CCM1Q_ZERO_SPAN(63);
static uint32_t object_mode_depth CCM1Q_DATA_AT(object_mode_depth) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t encoded_name_buffer CCM1Q_DATA_AT(encoded_name_buffer) = 0;
static uint8_t encoded_name_and_scope_stack_storage[855] CCM1Q_DATA_AT(encoded_name_and_scope_stack_storage) = {0};
static uint32_t scope_stack_base CCM1Q_DATA_AT(scope_stack_base) = 0;
static uint8_t object_mode CCM1Q_DATA_AT(object_mode) = 0;
CCM1Q_ZERO_SPAN(3);
static int32_t encoded_name_length CCM1Q_DATA_AT(encoded_name_length) = 0;
static uint32_t tail_match_groups CCM1Q_DATA_AT(tail_match_groups) = 0;
static uint32_t tail_match_svstk CCM1Q_DATA_AT(tail_match_svstk) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t saved_warning_suppression CCM1Q_DATA_AT(saved_warning_suppression) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t cxx_virtual_call_thunk_class CCM1Q_DATA_AT(cxx_virtual_call_thunk_class) = 0;
static uint32_t cxx_saved_adjustment_expression CCM1Q_DATA_AT(cxx_saved_adjustment_expression) = 0;
static uint32_t cxx_virtual_call_thunk_member CCM1Q_DATA_AT(cxx_virtual_call_thunk_member) = 0;
static uint8_t saved_info_suppression CCM1Q_DATA_AT(saved_info_suppression) = 0;
CCM1Q_ZERO_SPAN(3);
static int32_t cxx_virtual_cast_group_count CCM1Q_DATA_AT(cxx_virtual_cast_group_count) = 0;
static uint32_t cxx_deferred_token_replay CCM1Q_DATA_AT(cxx_deferred_token_replay) = 0;
CCM1Q_ZERO_SPAN(16);
static uint32_t cxx_virtual_call_classes CCM1Q_DATA_AT(cxx_virtual_call_classes) = 0;
static int32_t cxx_virtual_call_thunk_count CCM1Q_DATA_AT(cxx_virtual_call_thunk_count) = 0;
static uint32_t cxx_default_function_derivations CCM1Q_DATA_AT(cxx_default_function_derivations) = 0;
static uint32_t cxx_virtual_cast_thunk_groups CCM1Q_DATA_AT(cxx_virtual_cast_thunk_groups) = 0;
static int32_t cxx_active_thunk_original_method CCM1Q_DATA_AT(cxx_active_thunk_original_method) = 0;
static uint32_t cxx_virtual_call_symbols CCM1Q_DATA_AT(cxx_virtual_call_symbols) = 0;
static int32_t cxx_active_thunk_kind CCM1Q_DATA_AT(cxx_active_thunk_kind) = 0;
static uint32_t spill_closed_records CCM1Q_DATA_AT(spill_closed_records) = 0;
static uint32_t spill_closed_tail_storage CCM1Q_DATA_AT(spill_closed_tail_storage) = 0;
CCM1Q_ZERO_SPAN(16);
static uint32_t spill_open_records CCM1Q_DATA_AT(spill_open_records) = 0;
static uint32_t spill_open_tail_storage CCM1Q_DATA_AT(spill_open_tail_storage) = 0;
CCM1Q_ZERO_SPAN(16);
static uint32_t token_literal_next_cell_storage CCM1Q_DATA_AT(token_literal_next_cell_storage) = 0;
static uint32_t token_literal_cursor_storage CCM1Q_DATA_AT(token_literal_cursor_storage) = 0;
static uint8_t token_message_buffer[64] CCM1Q_DATA_AT(token_message_buffer) = {0};
static char peep_window_move_l_line[256] CCM1Q_DATA_AT(peep_window_move_l_line) = {0};
static enum PeepholeState peephole_state CCM1Q_DATA_AT(peephole_state) = PEEPHOLE_IDLE;
CCM1Q_ZERO_SPAN(4);
static char peep_window_move_l_pair_line[256] CCM1Q_DATA_AT(peep_window_move_l_pair_line) = {0};
static PeepholeStage peephole_after_word_move CCM1Q_DATA_AT(peephole_after_word_move) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_move_and_increment CCM1Q_DATA_AT(peephole_after_move_and_increment) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_test_of_move_destination CCM1Q_DATA_AT(peephole_after_test_of_move_destination) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_word_decrement CCM1Q_DATA_AT(peephole_after_word_decrement) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_compare_of_decrement CCM1Q_DATA_AT(peephole_after_compare_of_decrement) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_compare_of_increment CCM1Q_DATA_AT(peephole_after_compare_of_increment) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_move_of_decrement CCM1Q_DATA_AT(peephole_after_move_of_decrement) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_increment_of_move_destination CCM1Q_DATA_AT(peephole_after_increment_of_move_destination) = {0};
CCM1Q_ZERO_SPAN(7);
static char peep_window_move_w_line[256] CCM1Q_DATA_AT(peep_window_move_w_line) = {0};
static char peep_window_subq_line[256] CCM1Q_DATA_AT(peep_window_subq_line) = {0};
static PeepholeStage peephole_after_move_to_address_register CCM1Q_DATA_AT(peephole_after_move_to_address_register) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_move_from_address_register CCM1Q_DATA_AT(peephole_after_move_from_address_register) = {0};
CCM1Q_ZERO_SPAN(7);
static PeepholeStage peephole_after_long_register_move CCM1Q_DATA_AT(peephole_after_long_register_move) = {0};
CCM1Q_ZERO_SPAN(3);
static uint32_t reuse_free_entries CCM1Q_DATA_AT(reuse_free_entries) = 0;
static uint32_t reuse_entries CCM1Q_DATA_AT(reuse_entries) = 0;
static uint32_t compare_saw_volatile CCM1Q_DATA_AT(compare_saw_volatile) = 0;
static char integer_kind_storage[CCM1Q_TYPE_KIND_COUNT] CCM1Q_DATA_AT(integer_kind_storage) = {0};
CCM1Q_ZERO_SPAN(64);
static int32_t poll_hook_argument CCM1Q_DATA_AT(poll_hook_argument) = 0;
static uint32_t poll_hook_pending CCM1Q_DATA_AT(poll_hook_pending) = 0;
static uint8_t poll_hook_immediate CCM1Q_DATA_AT(poll_hook_immediate) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t poll_hook CCM1Q_DATA_AT(poll_hook) = 0;
static uint32_t allocated_bytes CCM1Q_DATA_AT(allocated_bytes) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t power_out_of_range CCM1Q_DATA_AT(power_out_of_range) = 0;
static uint32_t power_inexact CCM1Q_DATA_AT(power_inexact) = 0;
static uint32_t power_value CCM1Q_DATA_AT(power_value) = 0;
static uint32_t power_exponent CCM1Q_DATA_AT(power_exponent) = 0;
static uint32_t page_length CCM1Q_DATA_AT(page_length) = 0;
static uint32_t page_lines_remaining CCM1Q_DATA_AT(page_lines_remaining) = 0;
static uint32_t program_base_offset CCM1Q_DATA_AT(program_base_offset) = 0;
CCM1Q_ZERO_SPAN(4);
static char found_program_path[1032] CCM1Q_DATA_AT(found_program_path) = {0};
static char joined_path_buffer_storage[1032] CCM1Q_DATA_AT(joined_path_buffer_storage) = {0};
static char temporary_basename_storage[16] CCM1Q_DATA_AT(temporary_basename_storage) = {0};
static char temporary_process_digits_storage[8] CCM1Q_DATA_AT(temporary_process_digits_storage) = {0};
static uint32_t destination_2 CCM1Q_DATA_AT(destination_2) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t target_parts CCM1Q_DATA_AT(target_parts) = 0;
CCM1Q_ZERO_SPAN(28);
static uint8_t target_name_buffer CCM1Q_DATA_AT(target_name_buffer) = 0;
CCM1Q_ZERO_SPAN(79);
static uint32_t string_char_value_storage CCM1Q_DATA_AT(string_char_value_storage) = 0;
static uint8_t string_char_state CCM1Q_DATA_AT(string_char_state) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t console_interrupted CCM1Q_DATA_AT(console_interrupted) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t console_read_can_fail CCM1Q_DATA_AT(console_read_can_fail) = 0;
CCM1Q_ZERO_SPAN(3);
static int32_t saved_console_read_modes_storage CCM1Q_DATA_AT(saved_console_read_modes_storage) = 0;
static char saved_console_hook_flags_storage CCM1Q_DATA_AT(saved_console_hook_flags_storage) = 0;
CCM1Q_ZERO_SPAN(19);
static uint32_t previous_console_hook CCM1Q_DATA_AT(previous_console_hook) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t console_time_sample[12] CCM1Q_DATA_AT(console_time_sample) = {0};
CCM1Q_ZERO_SPAN(4);
static uint8_t command[260] CCM1Q_DATA_AT(command) = {0};
static uint32_t block CCM1Q_DATA_AT(block) = 0;
static uint32_t lp_find_file_data CCM1Q_DATA_AT(lp_find_file_data) = 0;
static uint32_t h_find_file CCM1Q_DATA_AT(h_find_file) = 0;
static uint32_t runtime_list_tail_address_storage CCM1Q_DATA_AT(runtime_list_tail_address_storage) = 0;
static uint32_t crt_new_handler CCM1Q_DATA_AT(crt_new_handler) = 0;
static uint32_t crt_zone_from_os CCM1Q_DATA_AT(crt_zone_from_os) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t time_zone_information[172] CCM1Q_DATA_AT(time_zone_information) = {0};
static int32_t cxx_anonymous_member_path_count CCM1Q_DATA_AT(cxx_anonymous_member_path_count) = 0;
static uint32_t cxx_anonymous_member_paths CCM1Q_DATA_AT(cxx_anonymous_member_paths) = 0;
static uint32_t last_declared_tag CCM1Q_DATA_AT(last_declared_tag) = 0;
static uint32_t identifier_pending CCM1Q_DATA_AT(identifier_pending) = 0;
static uint32_t cxx_declaration_seen CCM1Q_DATA_AT(cxx_declaration_seen) = 0;
static SdsSymbol *tag_definition_predecessor_storage CCM1Q_DATA_AT(tag_definition_predecessor) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsClassLookupState cxx_access_scope_names CCM1Q_DATA_AT(cxx_access_scope_names) = {0};
static uint32_t specifiers_declared_tag CCM1Q_DATA_AT(specifiers_declared_tag) = 0;
static int32_t cxx_access_scope_kind CCM1Q_DATA_AT(cxx_access_scope_kind) = 0;
static uint32_t cxx_access_symbol CCM1Q_DATA_AT(cxx_access_symbol) = 0;
static uint32_t cxx_access_scope_found CCM1Q_DATA_AT(cxx_access_scope_found) = 0;
static uint32_t char_type_class CCM1Q_DATA_AT(char_type_class) = 0;
static uint32_t shift_count_type_class CCM1Q_DATA_AT(shift_count_type_class) = 0;
static uint32_t clone_dependency_mask CCM1Q_DATA_AT(clone_dependency_mask) = 0;
static uint8_t crunching_stack_pop CCM1Q_DATA_AT(crunching_stack_pop) = 0;
static uint8_t clone_memory_class CCM1Q_DATA_AT(clone_memory_class) = 0;
static uint8_t peep_label_dangling CCM1Q_DATA_AT(peep_label_dangling) = 0;
CCM1Q_ZERO_SPAN(1);
static uint32_t cxx_static_destructor_list CCM1Q_DATA_AT(cxx_static_destructor_list) = 0;
static uint32_t cxx_static_constructor_list CCM1Q_DATA_AT(cxx_static_constructor_list) = 0;
static uint32_t cxx_deferred_definitions CCM1Q_DATA_AT(cxx_deferred_definitions) = 0;
static uint32_t cxx_referenced_static_functions CCM1Q_DATA_AT(cxx_referenced_static_functions) = 0;
static uint32_t cxx_static_initializers CCM1Q_DATA_AT(cxx_static_initializers) = 0;
static uint32_t cxx_deferred_virtual_thunks CCM1Q_DATA_AT(cxx_deferred_virtual_thunks) = 0;
static uint32_t reserved_registers CCM1Q_DATA_AT(reserved_registers) = 0;

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(ccm_current_node, ccm_current_node, 0)
CCM1Q_DATA_ALIAS(ccm_current_rule, ccm_current_rule, 0)
CCM1Q_DATA_ALIAS(ccm_internal_name_ids, ccm_internal_name_ids, 0)
CCM1Q_DATA_ALIAS(rule_output_scratch, rule_output_scratch, 0)
CCM1Q_DATA_ALIAS(ccm_special_temporary_selected, ccm_special_temporary_selected, 0)
CCM1Q_DATA_ALIAS(rputs_workspace, rputs_forward_text, 0)
CCM1Q_DATA_ALIAS(ccm_left_operand, ccm_left_operand, 0)
CCM1Q_DATA_ALIAS(rputs_pending, rputs_pending, 0)
CCM1Q_DATA_ALIAS(asm_template_cursor, asm_template_cursor, 0)
CCM1Q_DATA_ALIAS(ccm_temporary_count, ccm_temporary_count, 0)
CCM1Q_DATA_ALIAS(ccm_selected_temporaries, ccm_selected_temporaries, 0)
CCM1Q_DATA_ALIAS(ccm_right_operand, ccm_right_operand, 0)
CCM1Q_DATA_ALIAS(float_operand_text, float_operand_text, 0)
CCM1Q_DATA_ALIAS(float_operand_digits, float_operand_digits, 0)
CCM1Q_DATA_ALIAS(rule_kind_hex_buffer, rule_kind_hex_buffer_storage, 0)
CCM1Q_DATA_ALIAS(second_hex_text_buffer, second_hex_text_buffer_storage, 0)
CCM1Q_DATA_ALIAS(first_hex_text_buffer, first_hex_text_buffer_storage, 0)
CCM1Q_DATA_ALIAS(operator_hex_buffer, operator_hex_buffer_storage, 0)
CCM1Q_DATA_ALIAS(third_hex_text_buffer, third_hex_text_buffer_storage, 0)
CCM1Q_DATA_ALIAS(subexpression_item, subexpression_item, 0)
CCM1Q_DATA_ALIAS(subexpression_head, subexpression_head, 0)
CCM1Q_DATA_ALIAS(subexpression_tail, subexpression_candidates, 0)
CCM1Q_DATA_ALIAS(unit_mode, unit_mode, 0)
CCM1Q_DATA_ALIAS(current_mode, current_mode, 0)
CCM1Q_DATA_ALIAS(pending_mode_flag, pending_mode_flag, 0)
CCM1Q_DATA_ALIAS(saved_register_bytes, saved_register_bytes, 0)
CCM1Q_DATA_ALIAS(scope_number, scope_number, 0)
CCM1Q_DATA_ALIAS(object_mode_stack, object_mode_stack, 0)
CCM1Q_DATA_ALIAS(object_mode_depth, object_mode_depth, 0)
CCM1Q_DATA_ALIAS(encoded_name_buffer, encoded_name_buffer, 0)
CCM1Q_DATA_ALIAS(scope_stack_limit, encoded_name_and_scope_stack_storage, 255)
CCM1Q_DATA_ALIAS(scope_stack_base, scope_stack_base, 0)
CCM1Q_DATA_ALIAS(object_mode, object_mode, 0)
CCM1Q_DATA_ALIAS(encoded_name_length, encoded_name_length, 0)
CCM1Q_DATA_ALIAS(tail_match_groups, tail_match_groups, 0)
CCM1Q_DATA_ALIAS(tail_match_svstk, tail_match_svstk, 0)
CCM1Q_DATA_ALIAS(saved_warning_suppression, saved_warning_suppression, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_call_thunk_class, cxx_virtual_call_thunk_class, 0)
CCM1Q_DATA_ALIAS(cxx_saved_adjustment_expression, cxx_saved_adjustment_expression, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_call_thunk_member, cxx_virtual_call_thunk_member, 0)
CCM1Q_DATA_ALIAS(saved_info_suppression, saved_info_suppression, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_cast_group_count, cxx_virtual_cast_group_count, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_token_replay, cxx_deferred_token_replay, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_call_classes, cxx_virtual_call_classes, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_call_thunk_count, cxx_virtual_call_thunk_count, 0)
CCM1Q_DATA_ALIAS(cxx_default_function_derivations, cxx_default_function_derivations, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_cast_thunk_groups, cxx_virtual_cast_thunk_groups, 0)
CCM1Q_DATA_ALIAS(cxx_active_thunk_original_method, cxx_active_thunk_original_method, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_call_symbols, cxx_virtual_call_symbols, 0)
CCM1Q_DATA_ALIAS(cxx_active_thunk_kind, cxx_active_thunk_kind, 0)
CCM1Q_DATA_ALIAS(spill_closed_records, spill_closed_records, 0)
CCM1Q_DATA_ALIAS(spill_closed_tail, spill_closed_tail_storage, 0)
CCM1Q_DATA_ALIAS(spill_open_records, spill_open_records, 0)
CCM1Q_DATA_ALIAS(spill_open_tail, spill_open_tail_storage, 0)
CCM1Q_DATA_ALIAS(token_literal_next_cell, token_literal_next_cell_storage, 0)
CCM1Q_DATA_ALIAS(token_literal_cursor, token_literal_cursor_storage, 0)
CCM1Q_DATA_ALIAS(token_message_buffer, token_message_buffer, 0)
CCM1Q_DATA_ALIAS(peep_window_move_l_line, peep_window_move_l_line, 0)
CCM1Q_DATA_ALIAS(peephole_state, peephole_state, 0)
CCM1Q_DATA_ALIAS(peep_window_move_l_pair_line, peep_window_move_l_pair_line, 0)
CCM1Q_DATA_ALIAS(peephole_after_word_move, peephole_after_word_move, 0)
CCM1Q_DATA_ALIAS(peephole_after_move_and_increment, peephole_after_move_and_increment, 0)
CCM1Q_DATA_ALIAS(peephole_after_test_of_move_destination, peephole_after_test_of_move_destination, 0)
CCM1Q_DATA_ALIAS(peephole_after_word_decrement, peephole_after_word_decrement, 0)
CCM1Q_DATA_ALIAS(peephole_after_compare_of_decrement, peephole_after_compare_of_decrement, 0)
CCM1Q_DATA_ALIAS(peephole_after_compare_of_increment, peephole_after_compare_of_increment, 0)
CCM1Q_DATA_ALIAS(peephole_after_move_of_decrement, peephole_after_move_of_decrement, 0)
CCM1Q_DATA_ALIAS(peephole_after_increment_of_move_destination, peephole_after_increment_of_move_destination, 0)
CCM1Q_DATA_ALIAS(peep_window_move_w_line, peep_window_move_w_line, 0)
CCM1Q_DATA_ALIAS(peep_window_subq_line, peep_window_subq_line, 0)
CCM1Q_DATA_ALIAS(peephole_after_move_to_address_register, peephole_after_move_to_address_register, 0)
CCM1Q_DATA_ALIAS(peephole_after_move_from_address_register, peephole_after_move_from_address_register, 0)
CCM1Q_DATA_ALIAS(peephole_after_long_register_move, peephole_after_long_register_move, 0)
CCM1Q_DATA_ALIAS(reuse_free_entries, reuse_free_entries, 0)
CCM1Q_DATA_ALIAS(reuse_entries, reuse_entries, 0)
CCM1Q_DATA_ALIAS(compare_saw_volatile, compare_saw_volatile, 0)
CCM1Q_DATA_ALIAS(integer_kinds, integer_kind_storage, 0)
CCM1Q_DATA_ALIAS(cxx_base_override_marks, integer_kind_storage, 15)
CCM1Q_DATA_ALIAS(poll_hook_argument, poll_hook_argument, 0)
CCM1Q_DATA_ALIAS(poll_hook_pending, poll_hook_pending, 0)
CCM1Q_DATA_ALIAS(poll_hook_immediate, poll_hook_immediate, 0)
CCM1Q_DATA_ALIAS(poll_hook, poll_hook, 0)
CCM1Q_DATA_ALIAS(allocated_bytes, allocated_bytes, 0)
CCM1Q_DATA_ALIAS(power_out_of_range, power_out_of_range, 0)
CCM1Q_DATA_ALIAS(power_inexact, power_inexact, 0)
CCM1Q_DATA_ALIAS(power_value, power_value, 0)
CCM1Q_DATA_ALIAS(power_exponent, power_exponent, 0)
CCM1Q_DATA_ALIAS(page_length, page_length, 0)
CCM1Q_DATA_ALIAS(page_lines_remaining, page_lines_remaining, 0)
CCM1Q_DATA_ALIAS(program_base_offset, program_base_offset, 0)
CCM1Q_DATA_ALIAS(found_program_path, found_program_path, 0)
CCM1Q_DATA_ALIAS(joined_path_buffer, joined_path_buffer_storage, 0)
CCM1Q_DATA_ALIAS(temporary_basename, temporary_basename_storage, 0)
CCM1Q_DATA_ALIAS(temporary_process_digits, temporary_process_digits_storage, 0)
CCM1Q_DATA_ALIAS(temporary_directory, destination_2, 0)
CCM1Q_DATA_ALIAS(target_parts, target_parts, 0)
CCM1Q_DATA_ALIAS(target_name_buffer, target_name_buffer, 0)
CCM1Q_DATA_ALIAS(string_char_value, string_char_value_storage, 0)
CCM1Q_DATA_ALIAS(string_char_state, string_char_state, 0)
CCM1Q_DATA_ALIAS(console_interrupted, console_interrupted, 0)
CCM1Q_DATA_ALIAS(console_read_can_fail, console_read_can_fail, 0)
CCM1Q_DATA_ALIAS(saved_console_read_modes, saved_console_read_modes_storage, 0)
CCM1Q_DATA_ALIAS(saved_console_hook_flags, saved_console_hook_flags_storage, 0)
CCM1Q_DATA_ALIAS(previous_console_hook, previous_console_hook, 0)
CCM1Q_DATA_ALIAS(console_time_sample, console_time_sample, 0)
CCM1Q_DATA_ALIAS(crt_module_filename, command, 0)
CCM1Q_DATA_ALIAS(crt_wildcard_head, block, 0)
CCM1Q_DATA_ALIAS(crt_wildcard_tail, runtime_list_tail_address_storage, 0)
CCM1Q_DATA_ALIAS(native_new_handler, crt_new_handler, 0)
CCM1Q_DATA_ALIAS(crt_zone_from_os, crt_zone_from_os, 0)
CCM1Q_DATA_ALIAS(cxx_anonymous_member_path_count, cxx_anonymous_member_path_count, 0)
CCM1Q_DATA_ALIAS(cxx_anonymous_member_paths, cxx_anonymous_member_paths, 0)
CCM1Q_DATA_ALIAS(friend_tag_start, last_declared_tag, 0)
CCM1Q_DATA_ALIAS(identifier_pending, identifier_pending, 0)
CCM1Q_DATA_ALIAS(cxx_declaration_seen, cxx_declaration_seen, 0)
CCM1Q_DATA_ALIAS(tag_definition_predecessor, tag_definition_predecessor, 0)
CCM1Q_DATA_ALIAS(cxx_access_scope_names, cxx_access_scope_names, 0)
CCM1Q_DATA_ALIAS(friend_tag_declared_here, specifiers_declared_tag, 0)
CCM1Q_DATA_ALIAS(cxx_access_scope_kind, cxx_access_scope_kind, 0)
CCM1Q_DATA_ALIAS(cxx_access_symbol, cxx_access_symbol, 0)
CCM1Q_DATA_ALIAS(cxx_access_scope_found, cxx_access_scope_found, 0)
CCM1Q_DATA_ALIAS(char_type_class, char_type_class, 0)
CCM1Q_DATA_ALIAS(shift_count_type_class, shift_count_type_class, 0)
CCM1Q_DATA_ALIAS(clone_dependency_mask, clone_dependency_mask, 0)
CCM1Q_DATA_ALIAS(crunching_stack_pop, crunching_stack_pop, 0)
CCM1Q_DATA_ALIAS(clone_memory_class, clone_memory_class, 0)
CCM1Q_DATA_ALIAS(peep_label_dangling, peep_label_dangling, 0)
CCM1Q_DATA_ALIAS(cxx_static_destructor_list, cxx_static_destructor_list, 0)
CCM1Q_DATA_ALIAS(cxx_static_constructor_list, cxx_static_constructor_list, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_definitions, cxx_deferred_definitions, 0)
CCM1Q_DATA_ALIAS(cxx_referenced_static_functions, cxx_referenced_static_functions, 0)
CCM1Q_DATA_ALIAS(cxx_static_initializers, cxx_static_initializers, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_virtual_thunks, cxx_deferred_virtual_thunks, 0)
CCM1Q_DATA_ALIAS(reserved_registers, reserved_registers, 0)
