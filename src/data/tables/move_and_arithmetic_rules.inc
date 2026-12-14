/* Move, block copy and arithmetic rules. */

static SdsInstructionRule address_store_and_block_copy_forms[] CCM1Q_DATA_AT(address_store_and_block_copy_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_WIDE_INTEGER,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, pc_relative_symbol_only_operand_rules, move_l_r_g_1_g_lea_g_pc_1_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE, EXPR_ASSIGN, 0, 0,
         aggregate_or_member_pointer_via_memory_operand_rules, aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, move_brl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_WORD, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_BYTES, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template_2),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_LONG, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template_3),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_1_1_g_move_b_r_z_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_BYTE_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_1_g_move_b_r_z_1_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD, EXPR_ASSIGN, 0, 0,
         aggregate_or_member_pointer_via_memory_operand_rules, aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, move_wrl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG, EXPR_ASSIGN, 0, 0,
         aggregate_or_member_pointer_via_memory_operand_rules, aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, move_lrl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_WORDS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_w_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_TWO_LONGS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_FIVE_WORDS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template_2),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_LONGS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template_3),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_2_4_1_1_g_move_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_WORD_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_2_4_1_g_move_l_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_4_1_1_g_move_l_template),
};
static SdsInstructionRule block_move_assignment_forms[] CCM1Q_DATA_AT(block_move_assignment_forms) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_LONG_ALIGNED_BLOCK, EXPR_ASSIGN, 0, TEMPORARY_INTEGER,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_ll41_gmove_l_template),
};
static SdsInstructionRule *assign_rules_table[] CCM1Q_DATA_AT(assign_rules_table) = {
    &rule_byte_assign_form,
    &move_quick_to_byte_register_rule,
    &move_byte_to_data_operand_rule,
    &store_byte_with_spilled_index_rule,
    &clear_word_data_operand_rule,
    &move_quick_to_word_register_rule,
    &move_word_to_data_operand_rule,
    &clear_word_address_register_rule,
    &move_word_to_address_register_rule,
    &store_word_with_spilled_index_rule,
    &move_quick_to_long_register_rule,
    &clear_long_data_operand_rule,
    &move_quick_to_long_operand_via_register_rule,
    &move_long_to_data_operand_rule,
    &clear_long_address_register_rule,
    &move_signed_word_immediate_to_long_address_register_rule,
    &move_long_to_address_register_rule,
    &rule_long_assign_form,
    &rule_single_float_assign_form,
    &copy_single_float_in_memory_rule,
    &rule_wide_float_assign_form,
    &copy_wide_float_in_memory_rule,
    &load_effective_address_rule,
    &store_word_effective_address_rule,
    &store_long_effective_address_rule,
    &load_pc_relative_address_with_displacement_rule,
    &store_word_pc_relative_address_with_displacement_rule,
    &store_long_pc_relative_address_with_displacement_rule,
    &rule_operand_assign_form,
    &copy_byte_aligned_word_rule,
    &copy_three_bytes_rule,
    &copy_byte_aligned_long_rule,
    &copy_byte_aligned_block_rule,
    &copy_large_byte_aligned_block_rule,
    &copy_one_word_rule,
    &copy_one_long_rule,
    &copy_three_words_rule,
    &copy_two_longs_rule,
    &copy_five_words_rule,
    &copy_three_longs_rule,
    &copy_word_aligned_block_rule,
    &copy_large_word_aligned_block_rule,
    &copy_long_aligned_block_rule,
    &rule_block_move_assignment_forms,
    &rule_block_move_assignment_forms,
    &rule_block_move_assignment_forms,
    0
};
static SdsInstructionRule *fpu_assign_one_rule_slot CCM1Q_DATA_AT(fpu_assign_one_rule_slot) = 0;
static SdsInstructionRule *fmove_s_load_assign_rule_slot CCM1Q_DATA_AT(fmove_s_load_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_s_store_assign_rule_slot CCM1Q_DATA_AT(fmove_s_store_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_s_immediate_assign_rule_slot CCM1Q_DATA_AT(fmove_s_immediate_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_d_load_assign_rule_slot CCM1Q_DATA_AT(fmove_d_load_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_d_store_assign_rule_slot CCM1Q_DATA_AT(fmove_d_store_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_x_assign_rule_slot CCM1Q_DATA_AT(fmove_x_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_s_through_d0_assign_rule_slot CCM1Q_DATA_AT(fmove_s_through_d0_assign_rule_slot) = 0;
static SdsInstructionRule *fmove_d_through_d0_assign_rule_slot CCM1Q_DATA_AT(fmove_d_through_d0_assign_rule_slot) = 0;
CCM1Q_ZERO_SPAN(8);
static SdsInstructionRule bit_field_assignment_rules_supplementary_forms[] CCM1Q_DATA_AT(bit_field_assignment_rules_supplementary_forms) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         bit_field_via_memory_operand_rules, zero_constant_operand_rules, bfclr_l_o_l_template),
};
static SdsInstructionRule insert_data_register_into_bit_field_rule[] CCM1Q_DATA_AT(insert_data_register_into_bit_field_rule) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         bit_field_via_memory_operand_rules, compiler_register_integers_and_pointers_operand_rules, bfins_r_l_o_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, float_zero_constant_operand_rules, fmovecr_x_0x0f_l_template),
};
static SdsInstructionRule fmovecr_x_32_assign_form[] CCM1Q_DATA_AT(fmovecr_x_32_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, float_one_constant_operand_rules, fmovecr_x_0x32_l_template),
};
static SdsInstructionRule fmove_s_load_assign_form[] CCM1Q_DATA_AT(fmove_s_load_assign_form) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         single_float_via_float_register_operand_rules, single_float_source_operand_rules, fmove_s_r_l_template),
};
static SdsInstructionRule fmove_s_store_assign_form[] CCM1Q_DATA_AT(fmove_s_store_assign_form) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         single_float_fmove_store_operand_rules, single_float_via_float_register_operand_rules, fmove_s_r_l_template),
};
static SdsInstructionRule fmove_s_immediate_assign_form[] CCM1Q_DATA_AT(fmove_s_immediate_assign_form) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         wide_float_via_float_register_operand_rules, float_exact_single_constant_operand_rules, fmove_s_r_l_template_2),
};
static SdsInstructionRule fmove_d_load_assign_form[] CCM1Q_DATA_AT(fmove_d_load_assign_form) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         wide_float_via_float_register_operand_rules, wide_float_source_operand_rules, fmove_d_r_l_template),
};
static SdsInstructionRule fmove_d_store_assign_form[] CCM1Q_DATA_AT(fmove_d_store_assign_form) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         double_fmove_store_operand_rules, wide_float_via_float_register_operand_rules, fmove_d_r_l_template),
};
static SdsInstructionRule fmove_x_assign_form[] CCM1Q_DATA_AT(fmove_x_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fmove_x_r_l_template),
};
static SdsInstructionRule fmove_s_through_d0_assign_form[] CCM1Q_DATA_AT(fmove_s_through_d0_assign_form) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_DISABLED,
         immediate_displacement_indirect_operand_rules, single_float_via_float_register_operand_rules, move_l_d0_a7_move_l_l_1_d0_f_template),
};
static SdsInstructionRule fmove_d_through_d0_assign_form[] CCM1Q_DATA_AT(fmove_d_through_d0_assign_form) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_DISABLED,
         immediate_displacement_indirect_operand_rules, wide_float_via_float_register_operand_rules, move_l_d0_a7_move_l_l_1_d0_f_template_2),
};
static SdsInstructionRule byte_clear_alternate_assignment_rule CCM1Q_DATA_AT(byte_clear_alternate_assignment_rule) =
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, zero_constant_operand_rules, clr_b_l_template);
static SdsInstructionRule word_clear_alternate_assignment_rule CCM1Q_DATA_AT(word_clear_alternate_assignment_rule) =
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, zero_constant_operand_rules, clr_wl_template);
static SdsInstructionRule move_quick_alternate_assignment_rule CCM1Q_DATA_AT(move_quick_alternate_assignment_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, zero_constant_operand_rules, moveq_lrl_template);
static SdsInstructionRule match_floating_pair_in_memory_form[] CCM1Q_DATA_AT(match_floating_pair_in_memory_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         indirection_floats_operand_rules, float_no_value_operand_size_rules, compiler_empty_template_2),
};
static SdsInstructionRule *operand_add_rules[] CCM1Q_DATA_AT(operand_add_rules) = {
    &match_floating_pair_in_memory_rule,
    0
};
static SdsInstructionRule software_float_addition_assignment_forms[] CCM1Q_DATA_AT(software_float_addition_assignment_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, floating_pair_in_memory_operand_rules, x_n_adds_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, floating_pair_in_memory_operand_rules, x_n_addd_y_j3_template),
};
static SdsInstructionRule *addition_rules_supplementary_table[] CCM1Q_DATA_AT(addition_rules_supplementary_table) = {
    &add_single_floats_in_software_rule,
    &add_wide_floats_in_software_rule,
    0
};
static uint8_t addition_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(addition_rules_supplementary_table_padding) = {0};
static SdsInstructionRule subtract_supplementary_forms[] CCM1Q_DATA_AT(subtract_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT, 0, 0,
         indirection_floats_operand_rules, float_no_value_operand_size_rules, compiler_empty_template_2),
};
static SdsInstructionRule *operand_subtract_rules[] CCM1Q_DATA_AT(operand_subtract_rules) = {
    &rule_operand_subtract_form,
    0
};
static SdsInstructionRule software_float_subtraction_assignment_forms[] CCM1Q_DATA_AT(software_float_subtraction_assignment_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_difference_operand_rules, x_n_subs_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_difference_operand_rules, x_n_subd_y_j3_template),
};
static SdsInstructionRule *subtraction_rules_supplementary_table[] CCM1Q_DATA_AT(subtraction_rules_supplementary_table) = {
    &subtract_single_floats_in_software_rule,
    &subtract_wide_floats_in_software_rule,
    0
};
static uint8_t subtraction_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(subtraction_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_supplementary_forms[] CCM1Q_DATA_AT(multiply_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY, 0, 0,
         indirection_floats_operand_rules, float_no_value_operand_size_rules, compiler_empty_template_2),
};
static SdsInstructionRule *operand_multiply_rules[] CCM1Q_DATA_AT(operand_multiply_rules) = {
    &rule_operand_multiply_form,
    0
};
static SdsInstructionRule software_float_multiplication_assignment_forms[] CCM1Q_DATA_AT(software_float_multiplication_assignment_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_product_operand_rules, x_n_muls_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_product_operand_rules, x_n_muld_y_j3_template),
};
static SdsInstructionRule *multiplication_rules_supplementary_table[] CCM1Q_DATA_AT(multiplication_rules_supplementary_table) = {
    &multiply_single_floats_in_software_rule,
    &multiply_wide_floats_in_software_rule,
    0
};
static uint8_t multiplication_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(multiplication_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_bytes_supplementary_forms[] CCM1Q_DATA_AT(multiply_bytes_supplementary_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_BYTES, 0, 0,
         unsigned_byte_via_byte_logical_operand_rules, unsigned_byte_via_byte_logical_operand_rules, l_r_template),
};
static SdsInstructionRule byte_multiplication_expression_forms[] CCM1Q_DATA_AT(byte_multiplication_expression_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_BYTES, 0, 0,
         signed_byte_via_byte_logical_operand_rules, signed_byte_via_byte_logical_operand_rules, lr_4_template),
};
static SdsInstructionRule *multiply_bytes_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(multiply_bytes_words_and_pointers_operand_rules_table) = {
    &rule_word_multiply_bytes_form,
    0
};
static SdsInstructionRule *signed_byte_product_as_word_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_product_as_word_operand_rules_table) = {
    &rule_byte_multiplication_expression_forms,
    0
};
static SdsInstructionRule byte_multiplication_result_forms[] CCM1Q_DATA_AT(byte_multiplication_result_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, TEMPORARY_INTEGER,
         word_via_data_register_operand_rules, multiply_bytes_words_and_pointers_operand_rules, clr_wlmove_br1_lc_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, TEMPORARY_INTEGER,
         word_via_data_register_operand_rules, signed_byte_product_as_word_operand_rules, move_br1_lext_wlm_template),
};
static SdsInstructionRule *mul_bytes_rules_supplementary_table[] CCM1Q_DATA_AT(mul_bytes_rules_supplementary_table) = {
    &multiply_unsigned_bytes_to_word_rule,
    &multiply_signed_bytes_to_word_rule,
    0
};
static uint8_t mul_bytes_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(mul_bytes_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_words_supplementary_forms[] CCM1Q_DATA_AT(multiply_words_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_WORDS, 0, 0,
         unsigned_word_or_pointer_via_word_data_operand_rules, unsigned_word_or_pointer_via_word_data_operand_rules, l_r_template_2),
};
static SdsInstructionRule word_multiplication_expression_forms[] CCM1Q_DATA_AT(word_multiplication_expression_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_WORDS, 0, 0,
         signed_word_via_word_data_operand_rules, signed_word_via_word_data_operand_rules, lr_6_template),
};
static SdsInstructionRule *multiply_words_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(multiply_words_longs_and_pointers_operand_rules_table) = {
    &rule_long_multiply_words_form,
    0
};
static SdsInstructionRule *signed_word_product_as_long_operand_rules_table[] CCM1Q_DATA_AT(signed_word_product_as_long_operand_rules_table) = {
    &rule_word_multiplication_expression_forms,
    0
};
static SdsInstructionRule word_multiplication_result_forms[] CCM1Q_DATA_AT(word_multiplication_result_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, multiply_words_longs_and_pointers_operand_rules, move_wr1_lmulu_wr_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, signed_word_product_as_long_operand_rules, move_wr1_lmuls_wr_template),
};
static SdsInstructionRule *mul_words_rules_supplementary_table[] CCM1Q_DATA_AT(mul_words_rules_supplementary_table) = {
    &multiply_unsigned_words_to_long_rule,
    &multiply_signed_words_to_long_rule,
    0
};
static uint8_t mul_words_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(mul_words_rules_supplementary_table_padding) = {0};
static SdsInstructionRule divide_supplementary_forms[] CCM1Q_DATA_AT(divide_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE, 0, 0,
         indirection_floats_operand_rules, float_no_value_operand_size_rules, compiler_empty_template_2),
};
static SdsInstructionRule *operand_divide_rules[] CCM1Q_DATA_AT(operand_divide_rules) = {
    &rule_operand_divide_form,
    0
};
static SdsInstructionRule software_float_division_assignment_forms[] CCM1Q_DATA_AT(software_float_division_assignment_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_quotient_operand_rules, x_n_divs_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         high_priority_float_no_value_operand_size_rules, float_quotient_operand_rules, x_n_divd_y_j3_template),
};
static SdsInstructionRule *division_rules_supplementary_table[] CCM1Q_DATA_AT(division_rules_supplementary_table) = {
    &divide_single_floats_in_software_rule,
    &divide_wide_floats_in_software_rule,
    0
};
static SdsInstructionRule *empty_supplementary_rule_lists[9]
    CCM1Q_DATA_AT(empty_supplementary_rule_lists) = {0};
static SdsInstructionRule float_negation_operand_rule_data CCM1Q_DATA_AT(float_negation_operand_rule_data) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE, 0, 0,
         float_no_value_operand_size_rules, 0,
         compiler_empty_template_2);
static SdsInstructionRule *library_float_negation_operand_choices[]
    CCM1Q_DATA_AT(library_float_negation_operand_choices) = {&float_negation_operand_rule, 0};
static SdsInstructionRule library_negate_single_assignment_form CCM1Q_DATA_AT(library_negate_single_assignment_form) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, library_float_negation_rules, x_n_negs_y_j2);
static SdsInstructionRule library_negate_wide_assignment_form CCM1Q_DATA_AT(library_negate_wide_assignment_form) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, library_float_negation_rules, x_n_negd_y_j2);
static SdsInstructionRule unsigned_byte_to_word_conversion_form[] CCM1Q_DATA_AT(unsigned_byte_to_word_conversion_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_byte_via_byte_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule convert_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_byte_via_byte_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_word_or_pointer_via_word_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_words_and_pointers_operand_rules_table) = {
    &rule_word_convert_form,
    0
};
static SdsInstructionRule *convert_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_longs_and_pointers_operand_rules_table) = {
    &use_unsigned_byte_as_long_rule,
    0
};
static SdsInstructionRule *operand_convert_rules[] CCM1Q_DATA_AT(operand_convert_rules) = {
    &use_unsigned_word_as_long_rule,
    0
};
static SdsInstructionRule zero_extend_byte_assignment_forms[] CCM1Q_DATA_AT(zero_extend_byte_assignment_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, convert_words_and_pointers_operand_rules, clr_wlmove_brl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, convert_longs_and_pointers_operand_rules, moveq_l0_lmove_br_template),
};
static SdsInstructionRule assign_or_convert_supplementary_forms[] CCM1Q_DATA_AT(assign_or_convert_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, use_unsigned_word_as_long_operand_rules, moveq_l_0_l_move_w_r_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, compiler_empty_template_2),
};
static SdsInstructionRule *single_to_wide_float_memory_operand_rules_table[] CCM1Q_DATA_AT(single_to_wide_float_memory_operand_rules_table) = {
    &match_single_to_wide_float_memory_conversion_rule,
    0
};
static SdsInstructionRule *wide_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(wide_to_single_float_operand_rules_table) = {
    &match_wide_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule software_float_precision_conversion_forms[] CCM1Q_DATA_AT(software_float_precision_conversion_forms) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, single_to_wide_float_memory_operand_rules, x_n_stod_y_j2_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, wide_to_single_float_operand_rules, x_n_dtos_y_j2_template),
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(store_long_pc_relative_address_with_displacement_rule, address_store_and_block_copy_forms, 0)
CCM1Q_DATA_ALIAS(rule_operand_assign_form, address_store_and_block_copy_forms, 24)
CCM1Q_DATA_ALIAS(copy_byte_aligned_word_rule, address_store_and_block_copy_forms, 48)
CCM1Q_DATA_ALIAS(copy_three_bytes_rule, address_store_and_block_copy_forms, 72)
CCM1Q_DATA_ALIAS(copy_byte_aligned_long_rule, address_store_and_block_copy_forms, 96)
CCM1Q_DATA_ALIAS(copy_byte_aligned_block_rule, address_store_and_block_copy_forms, 120)
CCM1Q_DATA_ALIAS(copy_large_byte_aligned_block_rule, address_store_and_block_copy_forms, 144)
CCM1Q_DATA_ALIAS(copy_one_word_rule, address_store_and_block_copy_forms, 168)
CCM1Q_DATA_ALIAS(copy_one_long_rule, address_store_and_block_copy_forms, 192)
CCM1Q_DATA_ALIAS(copy_three_words_rule, address_store_and_block_copy_forms, 216)
CCM1Q_DATA_ALIAS(copy_two_longs_rule, address_store_and_block_copy_forms, 240)
CCM1Q_DATA_ALIAS(copy_five_words_rule, address_store_and_block_copy_forms, 264)
CCM1Q_DATA_ALIAS(copy_three_longs_rule, address_store_and_block_copy_forms, 288)
CCM1Q_DATA_ALIAS(copy_word_aligned_block_rule, address_store_and_block_copy_forms, 312)
CCM1Q_DATA_ALIAS(copy_large_word_aligned_block_rule, address_store_and_block_copy_forms, 336)
CCM1Q_DATA_ALIAS(copy_long_aligned_block_rule, address_store_and_block_copy_forms, 360)
CCM1Q_DATA_ALIAS(rule_block_move_assignment_forms, block_move_assignment_forms, 0)
CCM1Q_DATA_ALIAS(assign_rules, assign_rules_table, 0)
CCM1Q_DATA_ALIAS(clear_word_assignment_rule_slot, assign_rules_table, 16)
CCM1Q_DATA_ALIAS(clear_long_assignment_rule_slot, assign_rules_table, 44)
CCM1Q_DATA_ALIAS(bit_field_assignment_first_choice_slot, assign_rules_table, 176)
CCM1Q_DATA_ALIAS(bit_field_assignment_second_choice_slot, assign_rules_table, 180)
CCM1Q_DATA_ALIAS(fpu_assign_zero_rule_slot, assign_rules_table, 184)
CCM1Q_DATA_ALIAS(fpu_assign_one_rule_slot, fpu_assign_one_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_s_load_assign_rule_slot, fmove_s_load_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_s_store_assign_rule_slot, fmove_s_store_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_s_immediate_assign_rule_slot, fmove_s_immediate_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_d_load_assign_rule_slot, fmove_d_load_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_d_store_assign_rule_slot, fmove_d_store_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_x_assign_rule_slot, fmove_x_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_s_through_d0_assign_rule_slot, fmove_s_through_d0_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_d_through_d0_assign_rule_slot, fmove_d_through_d0_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(bit_field_assignment_rules_supplementary_forms, bit_field_assignment_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(insert_data_register_into_bit_field_rule, insert_data_register_into_bit_field_rule, 0)
CCM1Q_DATA_ALIAS(fmovecr_x_0f_assign_rule, fpu_assign_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fmovecr_x_32_assign_rule, fmovecr_x_32_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_s_load_assign_rule, fmove_s_load_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_s_store_assign_rule, fmove_s_store_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_s_immediate_assign_rule, fmove_s_immediate_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_d_load_assign_rule, fmove_d_load_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_d_store_assign_rule, fmove_d_store_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_x_assign_rule, fmove_x_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_s_through_d0_assign_rule, fmove_s_through_d0_assign_form, 0)
CCM1Q_DATA_ALIAS(fmove_d_through_d0_assign_rule, fmove_d_through_d0_assign_form, 0)
CCM1Q_DATA_ALIAS(byte_clear_alternate_assignment_rule, byte_clear_alternate_assignment_rule, 0)
CCM1Q_DATA_ALIAS(word_clear_alternate_assignment_rule, word_clear_alternate_assignment_rule, 0)
CCM1Q_DATA_ALIAS(move_quick_alternate_assignment_rule, move_quick_alternate_assignment_rule, 0)
CCM1Q_DATA_ALIAS(match_floating_pair_in_memory_rule, match_floating_pair_in_memory_form, 0)
CCM1Q_DATA_ALIAS(floating_pair_in_memory_operand_rules, operand_add_rules, 0)
CCM1Q_DATA_ALIAS(add_single_floats_in_software_rule, software_float_addition_assignment_forms, 0)
CCM1Q_DATA_ALIAS(add_wide_floats_in_software_rule, software_float_addition_assignment_forms, 24)
CCM1Q_DATA_ALIAS(addition_rules, addition_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_operand_subtract_form, addition_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(float_difference_operand_rules, operand_subtract_rules, 0)
CCM1Q_DATA_ALIAS(subtract_single_floats_in_software_rule, software_float_subtraction_assignment_forms, 0)
CCM1Q_DATA_ALIAS(subtract_wide_floats_in_software_rule, software_float_subtraction_assignment_forms, 24)
CCM1Q_DATA_ALIAS(subtraction_rules, subtraction_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_operand_multiply_form, subtraction_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(float_product_operand_rules, operand_multiply_rules, 0)
CCM1Q_DATA_ALIAS(multiply_single_floats_in_software_rule, software_float_multiplication_assignment_forms, 0)
CCM1Q_DATA_ALIAS(multiply_wide_floats_in_software_rule, software_float_multiplication_assignment_forms, 24)
CCM1Q_DATA_ALIAS(multiplication_rules, multiplication_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_word_multiply_bytes_form, multiplication_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(rule_byte_multiplication_expression_forms, byte_multiplication_expression_forms, 0)
CCM1Q_DATA_ALIAS(multiply_bytes_words_and_pointers_operand_rules, multiply_bytes_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_product_as_word_operand_rules, signed_byte_product_as_word_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(multiply_unsigned_bytes_to_word_rule, byte_multiplication_result_forms, 0)
CCM1Q_DATA_ALIAS(multiply_signed_bytes_to_word_rule, byte_multiplication_result_forms, 24)
CCM1Q_DATA_ALIAS(mul_bytes_rules, mul_bytes_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_long_multiply_words_form, mul_bytes_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(rule_word_multiplication_expression_forms, word_multiplication_expression_forms, 0)
CCM1Q_DATA_ALIAS(multiply_words_longs_and_pointers_operand_rules, multiply_words_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_product_as_long_operand_rules, signed_word_product_as_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(multiply_unsigned_words_to_long_rule, word_multiplication_result_forms, 0)
CCM1Q_DATA_ALIAS(multiply_signed_words_to_long_rule, word_multiplication_result_forms, 24)
CCM1Q_DATA_ALIAS(mul_words_rules, mul_words_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_operand_divide_form, mul_words_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(float_quotient_operand_rules, operand_divide_rules, 0)
CCM1Q_DATA_ALIAS(divide_single_floats_in_software_rule, software_float_division_assignment_forms, 0)
CCM1Q_DATA_ALIAS(divide_wide_floats_in_software_rule, software_float_division_assignment_forms, 24)
CCM1Q_DATA_ALIAS(division_rules, division_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(remainder_rules, division_rules_supplementary_table, 12)
CCM1Q_DATA_ALIAS(shift_left_rules, division_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(shift_right_rules, division_rules_supplementary_table, 20)
CCM1Q_DATA_ALIAS(bitwise_and_rules, division_rules_supplementary_table, 24)
CCM1Q_DATA_ALIAS(bitwise_or_rules, division_rules_supplementary_table, 28)
CCM1Q_DATA_ALIAS(bitwise_xor_rules, division_rules_supplementary_table, 32)
CCM1Q_DATA_ALIAS(complement_rules, division_rules_supplementary_table, 36)
CCM1Q_DATA_ALIAS(bit_field_extract_rules, division_rules_supplementary_table, 40)
CCM1Q_DATA_ALIAS(float_negation_operand_rule, float_negation_operand_rule_data, 0)
CCM1Q_DATA_ALIAS(library_float_negation_rules, library_float_negation_operand_choices, 0)
CCM1Q_DATA_ALIAS(negate_rules, library_negate_wide_assignment_form, 20)
CCM1Q_DATA_ALIAS(rule_word_convert_form, library_negate_wide_assignment_form, 24)
CCM1Q_DATA_ALIAS(use_unsigned_byte_as_long_rule, convert_longs_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(use_unsigned_word_as_long_rule, convert_longs_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(convert_words_and_pointers_operand_rules, convert_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(convert_longs_and_pointers_operand_rules, convert_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(use_unsigned_word_as_long_operand_rules, operand_convert_rules, 0)
CCM1Q_DATA_ALIAS(load_zero_extended_byte_as_word_rule, zero_extend_byte_assignment_forms, 0)
CCM1Q_DATA_ALIAS(load_zero_extended_byte_as_long_rule, zero_extend_byte_assignment_forms, 24)
CCM1Q_DATA_ALIAS(load_zero_extended_word_as_long_rule, assign_or_convert_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(match_single_to_wide_float_memory_conversion_rule, assign_or_convert_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(match_wide_to_single_float_conversion_rule, assign_or_convert_supplementary_forms, 48)
CCM1Q_DATA_ALIAS(single_to_wide_float_memory_operand_rules, single_to_wide_float_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_to_single_float_operand_rules, wide_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(convert_single_to_wide_float_in_software_rule, software_float_precision_conversion_forms, 0)
CCM1Q_DATA_ALIAS(convert_wide_to_single_float_in_software_rule, software_float_precision_conversion_forms, 24)
