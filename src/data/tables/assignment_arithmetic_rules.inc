/* Assignment and compound arithmetic rules. */

static SdsInstructionRule add_assign_forms[] CCM1Q_DATA_AT(add_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, one_through_eight_constant_operand_rules, addq_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         byte_memory_or_auto_update_operand_rules, delegate_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, one_through_eight_constant_operand_rules, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, one_through_eight_constant_operand_rules, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, one_through_eight_constant_operand_rules, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, operand_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, word_via_data_register_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, one_through_eight_constant_operand_rules, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, one_through_eight_constant_operand_rules, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, one_through_eight_constant_operand_rules, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_integers_and_pointers_operand_rules, lea_rll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, operand_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         long_memory_or_auto_update_operand_rules, long_via_data_register_operand_rules, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         long_memory_or_auto_update_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zadd_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnaddes_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnadded_yj2_template),
};
static SdsInstructionRule *add_assign_rules_table[] CCM1Q_DATA_AT(add_assign_rules_table) = {
    &byte_add_assign_negative_quick_to_data_operand_rule,
    &byte_add_assign_quick_to_data_operand_rule,
    &byte_add_assign_byte_operand_to_data_register_rule,
    &byte_add_assign_data_register_to_indexed_or_direct_memory_rule,
    &byte_add_assign_byte_immediate_to_data_operand_rule,
    &word_add_assign_negative_quick_to_data_register_rule,
    &word_add_assign_negative_quick_to_address_register_rule,
    &word_add_assign_negative_quick_to_data_operand_rule,
    &word_add_assign_quick_to_data_register_rule,
    &word_add_assign_quick_to_address_register_rule,
    &word_add_assign_quick_to_data_operand_rule,
    &word_add_assign_value_to_data_register_rule,
    &word_add_assign_value_to_address_register_rule,
    &word_add_assign_data_register_to_indexed_or_direct_memory_rule,
    &word_add_assign_immediate_or_symbol_to_data_operand_rule,
    &long_add_assign_negative_quick_to_data_register_rule,
    &long_add_assign_negative_quick_to_address_register_rule,
    &long_add_assign_negative_quick_to_data_operand_rule,
    &long_add_assign_quick_to_data_register_rule,
    &long_add_assign_quick_to_address_register_rule,
    &long_add_assign_quick_to_data_operand_rule,
    &long_add_assign_effective_address_address_register_rule,
    &long_add_assign_value_to_data_register_rule,
    &long_add_assign_value_to_address_register_rule,
    &long_add_assign_data_register_to_indexed_or_direct_memory_rule,
    &long_add_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule,
    &long_add_assign_immediate_or_symbol_to_data_operand_rule,
    &single_float_add_assign_software_memory_rule,
    &wide_float_add_assign_software_memory_rule,
    0
};
static SdsInstructionRule *fadd_d_add_assign_rule_slot CCM1Q_DATA_AT(fadd_d_add_assign_rule_slot) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_add_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_add_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fadd_x_r_l_template),
};
static SdsInstructionRule fadd_s_immediate_add_assign_form[] CCM1Q_DATA_AT(fadd_s_immediate_add_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         floating_register_operand_rules, float_exact_single_constant_operand_rules, fadd_s_r_l_template),
};
static SdsInstructionRule fadd_s_add_assign_rule CCM1Q_DATA_AT(fadd_s_add_assign_rule) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         floating_register_operand_rules, single_float_source_operand_rules, fadd_s_r_l_2);
static SdsInstructionRule fadd_d_add_assign_rule CCM1Q_DATA_AT(fadd_d_add_assign_rule) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         floating_register_operand_rules, wide_float_source_operand_rules, fadd_d_r_l);
static SdsInstructionRule sub_assign_forms[] CCM1Q_DATA_AT(sub_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, one_through_eight_constant_operand_rules, subq_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         byte_memory_or_auto_update_operand_rules, delegate_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, one_through_eight_constant_operand_rules, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, one_through_eight_constant_operand_rules, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, one_through_eight_constant_operand_rules, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, operand_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, word_via_data_register_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, one_through_eight_constant_operand_rules, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, one_through_eight_constant_operand_rules, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, one_through_eight_constant_operand_rules, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_integers_and_pointers_operand_rules, sub_wrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, operand_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         long_via_address_register_operand_rules, operand_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         long_memory_or_auto_update_operand_rules, long_via_data_register_operand_rules, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         long_memory_or_auto_update_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zsub_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnsubes_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnsubed_yj2_template),
};
static SdsInstructionRule *sub_assign_rules_table[] CCM1Q_DATA_AT(sub_assign_rules_table) = {
    &byte_subtract_assign_negative_quick_to_data_operand_rule,
    &byte_subtract_assign_quick_to_data_operand_rule,
    &byte_subtract_assign_byte_operand_to_data_register_rule,
    &byte_subtract_assign_data_register_to_indexed_or_direct_memory_rule,
    &byte_subtract_assign_byte_immediate_to_data_operand_rule,
    &word_subtract_assign_negative_quick_to_data_register_rule,
    &word_subtract_assign_negative_quick_to_address_register_rule,
    &word_subtract_assign_negative_quick_to_data_operand_rule,
    &word_subtract_assign_quick_to_data_register_rule,
    &word_subtract_assign_quick_to_address_register_rule,
    &word_subtract_assign_quick_to_data_operand_rule,
    &word_subtract_assign_value_to_data_register_rule,
    &word_subtract_assign_value_to_address_register_rule,
    &word_subtract_assign_data_register_to_indexed_or_direct_memory_rule,
    &word_subtract_assign_immediate_or_symbol_to_data_operand_rule,
    &long_subtract_assign_negative_quick_to_data_register_rule,
    &long_subtract_assign_negative_quick_to_address_register_rule,
    &long_subtract_assign_negative_quick_to_data_operand_rule,
    &long_subtract_assign_quick_to_data_register_rule,
    &long_subtract_assign_quick_to_address_register_rule,
    &long_subtract_assign_quick_to_data_operand_rule,
    &long_subtract_assign_signed_immediate_or_symbol_to_address_register_rule,
    &long_subtract_assign_value_to_data_register_rule,
    &long_subtract_assign_value_to_address_register_rule,
    &long_subtract_assign_data_register_to_indexed_or_direct_memory_rule,
    &long_subtract_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule,
    &long_subtract_assign_immediate_or_symbol_to_data_operand_rule,
    &single_float_subtract_assign_software_memory_rule,
    &wide_float_subtract_assign_software_memory_rule,
    0
};
static SdsInstructionRule *fsub_d_sub_assign_rule_slot CCM1Q_DATA_AT(fsub_d_sub_assign_rule_slot) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_subtract_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_subtract_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fsub_x_r_l_template),
};
static SdsInstructionRule fsub_s_immediate_sub_assign_form[] CCM1Q_DATA_AT(fsub_s_immediate_sub_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         floating_register_operand_rules, float_exact_single_constant_operand_rules, fsub_s_r_l_template),
};
static SdsInstructionRule fsub_s_sub_assign_rule CCM1Q_DATA_AT(fsub_s_sub_assign_rule) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         floating_register_operand_rules, single_float_source_operand_rules, fsub_s_r_l_2);
static SdsInstructionRule fsub_d_sub_assign_rule CCM1Q_DATA_AT(fsub_d_sub_assign_rule) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         floating_register_operand_rules, wide_float_source_operand_rules, fsub_d_r_l);
static SdsInstructionRule comparison_forms[] CCM1Q_DATA_AT(comparison_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, zero_constant_operand_rules, tst_bl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         byte_via_data_register_operand_rules, operand_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_byte_integers_operand_rules, indirection_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         word_alterable_data_operand_rules, zero_constant_operand_rules, tst_wl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         word_data_or_address_register_operand_rules, operand_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_words_and_pointers_operand_rules, indirection_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, zero_constant_operand_rules, tst_ll_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, TEMPORARY_SPECIAL_REGISTER,
         delegate_longs_and_pointers_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zcmp_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         long_via_address_register_operand_rules, operand_integers_and_pointers_operand_rules, cmp_wrl_0_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         delegate_longs_and_pointers_operand_rules, operand_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_longs_and_pointers_operand_rules, indirection_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         preferred_single_float_no_value_operand_size_rules, indirection_single_float_operand_rules, xncmps_yj2_tst_wd_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         preferred_wide_float_no_value_operand_size_rules, indirection_wide_float_operand_rules, xncmpd_yj2_tst_wd_template),
};
static SdsInstructionRule *comparison_rules_table[] CCM1Q_DATA_AT(comparison_rules_table) = {
    &byte_compare_memory_or_data_register_with_zero_constant_rule,
    &byte_compare_memory_or_data_register_with_byte_immediate_rule,
    &byte_compare_data_register_with_byte_operand_rule,
    &byte_compare_indexed_memory_with_indexed_memory_rule,
    &compare_word_with_zero_rule,
    &word_compare_memory_or_data_register_with_word_immediate_or_symbol_rule,
    &word_compare_integer_register_with_value_rule,
    &word_compare_indexed_memory_with_indexed_memory_rule,
    &compare_long_with_zero_rule,
    &long_compare_integer_register_with_signed_byte_immediate_rule,
    &word_compare_address_register_with_signed_word_immediate_or_symbol_rule,
    &long_compare_memory_or_data_register_with_long_immediate_or_symbol_rule,
    &long_compare_integer_register_with_value_rule,
    &long_compare_indexed_memory_with_indexed_memory_rule,
    &compare_single_floats_in_software_rule,
    &compare_wide_floats_in_software_rule,
    0
};
static SdsInstructionRule *fcmp_x_test_value_rule_slot CCM1Q_DATA_AT(fcmp_x_test_value_rule_slot) = 0;
static SdsInstructionRule *fcmp_s_immediate_test_value_rule_slot CCM1Q_DATA_AT(fcmp_s_immediate_test_value_rule_slot) = 0;
static SdsInstructionRule *fcmp_s_test_value_rule_slot CCM1Q_DATA_AT(fcmp_s_test_value_rule_slot) = 0;
static SdsInstructionRule *fcmp_d_test_value_rule_slot CCM1Q_DATA_AT(fcmp_d_test_value_rule_slot) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_compare_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_compare_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         floating_register_operand_rules, float_zero_constant_operand_rules, ftst_x_l_template),
};
static SdsInstructionRule ftst_s_test_value_form[] CCM1Q_DATA_AT(ftst_s_test_value_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         single_float_source_operand_rules, float_zero_constant_operand_rules, ftst_s_l_template),
};
static SdsInstructionRule ftst_d_test_value_rule CCM1Q_DATA_AT(ftst_d_test_value_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         wide_float_source_operand_rules, float_zero_constant_operand_rules, ftst_d_l_template);
static SdsInstructionRule fcmp_x_test_value_rule CCM1Q_DATA_AT(fcmp_x_test_value_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         floating_register_operand_rules, floating_register_operand_rules, fcmp_x_r_l);
static SdsInstructionRule fcmp_s_immediate_test_value_rule CCM1Q_DATA_AT(fcmp_s_immediate_test_value_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         floating_register_operand_rules, float_exact_single_constant_operand_rules, fcmp_s_r_l);
static SdsInstructionRule fcmp_s_test_value_rule CCM1Q_DATA_AT(fcmp_s_test_value_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         floating_register_operand_rules, single_float_source_operand_rules, fcmp_s_r_l_2);
static SdsInstructionRule fcmp_d_test_value_rule CCM1Q_DATA_AT(fcmp_d_test_value_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         floating_register_operand_rules, wide_float_source_operand_rules, fcmp_d_r_l);
static SdsInstructionRule multiply_assign_supplementary_forms[] CCM1Q_DATA_AT(multiply_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         delegate_byte_integers_operand_rules, delegate_byte_integers_operand_rules, mulu_wrl_template),
};
static SdsInstructionRule mul_assign_forms[] CCM1Q_DATA_AT(mul_assign_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         word_via_data_register_operand_rules, word_data_operand_rules, mulu_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, TEMPORARY_INDEX,
         long_via_d0_operand_rules, long_via_d1_operand_rules, xlmul_y_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, TEMPORARY_INDEX,
         long_via_d1_operand_rules, long_via_d0_operand_rules, exg_d0_d1_xlmul_ye_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnmules_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnmuled_yj2_template),
};
static SdsInstructionRule *mul_assign_rules_table[] CCM1Q_DATA_AT(mul_assign_rules_table) = {
    &rule_byte_multiply_assign_form,
    &word_multiply_assign_value_to_data_register_rule,
    &long_multiply_assign_d1_to_d0_rule,
    &long_multiply_assign_d0_to_d1_rule,
    &single_float_multiply_assign_software_memory_rule,
    &wide_float_multiply_assign_software_memory_rule,
    0
};
static SdsInstructionRule *fmul_d_mul_assign_rule_slot CCM1Q_DATA_AT(fmul_d_mul_assign_rule_slot) = 0;
static uint8_t long_multiply_assign_rules_supplementary_forms_padding[8] CCM1Q_DATA_AT(long_multiply_assign_rules_supplementary_forms_padding) = {0};
static SdsInstructionRule long_multiply_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(long_multiply_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         long_via_data_register_operand_rules, long_data_operand_rules, mulu_l_r_l_template),
};
static SdsInstructionRule fpu_multiply_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_multiply_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fmul_x_r_l_template),
};
static SdsInstructionRule fmul_s_immediate_mul_assign_form[] CCM1Q_DATA_AT(fmul_s_immediate_mul_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         floating_register_operand_rules, float_exact_single_constant_operand_rules, fmul_s_r_l_template),
};
static SdsInstructionRule fmul_s_mul_assign_rule CCM1Q_DATA_AT(fmul_s_mul_assign_rule) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         floating_register_operand_rules, single_float_source_operand_rules, fmul_s_r_l_2);
static SdsInstructionRule fmul_d_mul_assign_rule CCM1Q_DATA_AT(fmul_d_mul_assign_rule) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         floating_register_operand_rules, wide_float_source_operand_rules, fmul_d_r_l);

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(byte_add_assign_negative_quick_to_data_operand_rule, add_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_add_assign_quick_to_data_operand_rule, add_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_add_assign_byte_operand_to_data_register_rule, add_assign_forms, 48)
CCM1Q_DATA_ALIAS(byte_add_assign_data_register_to_indexed_or_direct_memory_rule, add_assign_forms, 72)
CCM1Q_DATA_ALIAS(byte_add_assign_byte_immediate_to_data_operand_rule, add_assign_forms, 96)
CCM1Q_DATA_ALIAS(word_add_assign_negative_quick_to_data_register_rule, add_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_add_assign_negative_quick_to_address_register_rule, add_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_add_assign_negative_quick_to_data_operand_rule, add_assign_forms, 168)
CCM1Q_DATA_ALIAS(word_add_assign_quick_to_data_register_rule, add_assign_forms, 192)
CCM1Q_DATA_ALIAS(word_add_assign_quick_to_address_register_rule, add_assign_forms, 216)
CCM1Q_DATA_ALIAS(word_add_assign_quick_to_data_operand_rule, add_assign_forms, 240)
CCM1Q_DATA_ALIAS(word_add_assign_value_to_data_register_rule, add_assign_forms, 264)
CCM1Q_DATA_ALIAS(word_add_assign_value_to_address_register_rule, add_assign_forms, 288)
CCM1Q_DATA_ALIAS(word_add_assign_data_register_to_indexed_or_direct_memory_rule, add_assign_forms, 312)
CCM1Q_DATA_ALIAS(word_add_assign_immediate_or_symbol_to_data_operand_rule, add_assign_forms, 336)
CCM1Q_DATA_ALIAS(long_add_assign_negative_quick_to_data_register_rule, add_assign_forms, 360)
CCM1Q_DATA_ALIAS(long_add_assign_negative_quick_to_address_register_rule, add_assign_forms, 384)
CCM1Q_DATA_ALIAS(long_add_assign_negative_quick_to_data_operand_rule, add_assign_forms, 408)
CCM1Q_DATA_ALIAS(long_add_assign_quick_to_data_register_rule, add_assign_forms, 432)
CCM1Q_DATA_ALIAS(long_add_assign_quick_to_address_register_rule, add_assign_forms, 456)
CCM1Q_DATA_ALIAS(long_add_assign_quick_to_data_operand_rule, add_assign_forms, 480)
CCM1Q_DATA_ALIAS(long_add_assign_effective_address_address_register_rule, add_assign_forms, 504)
CCM1Q_DATA_ALIAS(long_add_assign_value_to_data_register_rule, add_assign_forms, 528)
CCM1Q_DATA_ALIAS(long_add_assign_value_to_address_register_rule, add_assign_forms, 552)
CCM1Q_DATA_ALIAS(long_add_assign_data_register_to_indexed_or_direct_memory_rule, add_assign_forms, 576)
CCM1Q_DATA_ALIAS(long_add_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule, add_assign_forms, 600)
CCM1Q_DATA_ALIAS(long_add_assign_immediate_or_symbol_to_data_operand_rule, add_assign_forms, 624)
CCM1Q_DATA_ALIAS(single_float_add_assign_software_memory_rule, add_assign_forms, 648)
CCM1Q_DATA_ALIAS(wide_float_add_assign_software_memory_rule, add_assign_forms, 672)
CCM1Q_DATA_ALIAS(add_assign_rules, add_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(fadd_x_add_assign_rule_slot, add_assign_rules_table, 108)
CCM1Q_DATA_ALIAS(fadd_s_immediate_add_assign_rule_slot, add_assign_rules_table, 112)
CCM1Q_DATA_ALIAS(fadd_s_add_assign_rule_slot, add_assign_rules_table, 116)
CCM1Q_DATA_ALIAS(fadd_d_add_assign_rule_slot, fadd_d_add_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fadd_x_add_assign_rule, fpu_add_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fadd_s_immediate_add_assign_rule, fadd_s_immediate_add_assign_form, 0)
CCM1Q_DATA_ALIAS(fadd_s_add_assign_rule, fadd_s_add_assign_rule, 0)
CCM1Q_DATA_ALIAS(fadd_d_add_assign_rule, fadd_d_add_assign_rule, 0)
CCM1Q_DATA_ALIAS(byte_subtract_assign_negative_quick_to_data_operand_rule, sub_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_subtract_assign_quick_to_data_operand_rule, sub_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_subtract_assign_byte_operand_to_data_register_rule, sub_assign_forms, 48)
CCM1Q_DATA_ALIAS(byte_subtract_assign_data_register_to_indexed_or_direct_memory_rule, sub_assign_forms, 72)
CCM1Q_DATA_ALIAS(byte_subtract_assign_byte_immediate_to_data_operand_rule, sub_assign_forms, 96)
CCM1Q_DATA_ALIAS(word_subtract_assign_negative_quick_to_data_register_rule, sub_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_subtract_assign_negative_quick_to_address_register_rule, sub_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_subtract_assign_negative_quick_to_data_operand_rule, sub_assign_forms, 168)
CCM1Q_DATA_ALIAS(word_subtract_assign_quick_to_data_register_rule, sub_assign_forms, 192)
CCM1Q_DATA_ALIAS(word_subtract_assign_quick_to_address_register_rule, sub_assign_forms, 216)
CCM1Q_DATA_ALIAS(word_subtract_assign_quick_to_data_operand_rule, sub_assign_forms, 240)
CCM1Q_DATA_ALIAS(word_subtract_assign_value_to_data_register_rule, sub_assign_forms, 264)
CCM1Q_DATA_ALIAS(word_subtract_assign_value_to_address_register_rule, sub_assign_forms, 288)
CCM1Q_DATA_ALIAS(word_subtract_assign_data_register_to_indexed_or_direct_memory_rule, sub_assign_forms, 312)
CCM1Q_DATA_ALIAS(word_subtract_assign_immediate_or_symbol_to_data_operand_rule, sub_assign_forms, 336)
CCM1Q_DATA_ALIAS(long_subtract_assign_negative_quick_to_data_register_rule, sub_assign_forms, 360)
CCM1Q_DATA_ALIAS(long_subtract_assign_negative_quick_to_address_register_rule, sub_assign_forms, 384)
CCM1Q_DATA_ALIAS(long_subtract_assign_negative_quick_to_data_operand_rule, sub_assign_forms, 408)
CCM1Q_DATA_ALIAS(long_subtract_assign_quick_to_data_register_rule, sub_assign_forms, 432)
CCM1Q_DATA_ALIAS(long_subtract_assign_quick_to_address_register_rule, sub_assign_forms, 456)
CCM1Q_DATA_ALIAS(long_subtract_assign_quick_to_data_operand_rule, sub_assign_forms, 480)
CCM1Q_DATA_ALIAS(long_subtract_assign_signed_immediate_or_symbol_to_address_register_rule, sub_assign_forms, 504)
CCM1Q_DATA_ALIAS(long_subtract_assign_value_to_data_register_rule, sub_assign_forms, 528)
CCM1Q_DATA_ALIAS(long_subtract_assign_value_to_address_register_rule, sub_assign_forms, 552)
CCM1Q_DATA_ALIAS(long_subtract_assign_data_register_to_indexed_or_direct_memory_rule, sub_assign_forms, 576)
CCM1Q_DATA_ALIAS(long_subtract_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule, sub_assign_forms, 600)
CCM1Q_DATA_ALIAS(long_subtract_assign_immediate_or_symbol_to_data_operand_rule, sub_assign_forms, 624)
CCM1Q_DATA_ALIAS(single_float_subtract_assign_software_memory_rule, sub_assign_forms, 648)
CCM1Q_DATA_ALIAS(wide_float_subtract_assign_software_memory_rule, sub_assign_forms, 672)
CCM1Q_DATA_ALIAS(sub_assign_rules, sub_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(fsub_x_sub_assign_rule_slot, sub_assign_rules_table, 108)
CCM1Q_DATA_ALIAS(fsub_s_immediate_sub_assign_rule_slot, sub_assign_rules_table, 112)
CCM1Q_DATA_ALIAS(fsub_s_sub_assign_rule_slot, sub_assign_rules_table, 116)
CCM1Q_DATA_ALIAS(fsub_d_sub_assign_rule_slot, fsub_d_sub_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(fsub_x_sub_assign_rule, fpu_subtract_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fsub_s_immediate_sub_assign_rule, fsub_s_immediate_sub_assign_form, 0)
CCM1Q_DATA_ALIAS(fsub_s_sub_assign_rule, fsub_s_sub_assign_rule, 0)
CCM1Q_DATA_ALIAS(fsub_d_sub_assign_rule, fsub_d_sub_assign_rule, 0)
CCM1Q_DATA_ALIAS(byte_compare_memory_or_data_register_with_zero_constant_rule, comparison_forms, 0)
CCM1Q_DATA_ALIAS(byte_compare_memory_or_data_register_with_byte_immediate_rule, comparison_forms, 24)
CCM1Q_DATA_ALIAS(byte_compare_data_register_with_byte_operand_rule, comparison_forms, 48)
CCM1Q_DATA_ALIAS(byte_compare_indexed_memory_with_indexed_memory_rule, comparison_forms, 72)
CCM1Q_DATA_ALIAS(compare_word_with_zero_rule, comparison_forms, 96)
CCM1Q_DATA_ALIAS(word_compare_memory_or_data_register_with_word_immediate_or_symbol_rule, comparison_forms, 120)
CCM1Q_DATA_ALIAS(word_compare_integer_register_with_value_rule, comparison_forms, 144)
CCM1Q_DATA_ALIAS(word_compare_indexed_memory_with_indexed_memory_rule, comparison_forms, 168)
CCM1Q_DATA_ALIAS(compare_long_with_zero_rule, comparison_forms, 192)
CCM1Q_DATA_ALIAS(long_compare_integer_register_with_signed_byte_immediate_rule, comparison_forms, 216)
CCM1Q_DATA_ALIAS(word_compare_address_register_with_signed_word_immediate_or_symbol_rule, comparison_forms, 240)
CCM1Q_DATA_ALIAS(long_compare_memory_or_data_register_with_long_immediate_or_symbol_rule, comparison_forms, 264)
CCM1Q_DATA_ALIAS(long_compare_integer_register_with_value_rule, comparison_forms, 288)
CCM1Q_DATA_ALIAS(long_compare_indexed_memory_with_indexed_memory_rule, comparison_forms, 312)
CCM1Q_DATA_ALIAS(compare_single_floats_in_software_rule, comparison_forms, 336)
CCM1Q_DATA_ALIAS(compare_wide_floats_in_software_rule, comparison_forms, 360)
CCM1Q_DATA_ALIAS(comparison_rules, comparison_rules_table, 0)
CCM1Q_DATA_ALIAS(ftst_x_test_value_rule_slot, comparison_rules_table, 56)
CCM1Q_DATA_ALIAS(ftst_s_test_value_rule_slot, comparison_rules_table, 60)
CCM1Q_DATA_ALIAS(ftst_d_test_value_rule_slot, comparison_rules_table, 64)
CCM1Q_DATA_ALIAS(fcmp_x_test_value_rule_slot, fcmp_x_test_value_rule_slot, 0)
CCM1Q_DATA_ALIAS(fcmp_s_immediate_test_value_rule_slot, fcmp_s_immediate_test_value_rule_slot, 0)
CCM1Q_DATA_ALIAS(fcmp_s_test_value_rule_slot, fcmp_s_test_value_rule_slot, 0)
CCM1Q_DATA_ALIAS(fcmp_d_test_value_rule_slot, fcmp_d_test_value_rule_slot, 0)
CCM1Q_DATA_ALIAS(ftst_x_test_value_rule, fpu_compare_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(ftst_s_test_value_rule, ftst_s_test_value_form, 0)
CCM1Q_DATA_ALIAS(ftst_d_test_value_rule, ftst_d_test_value_rule, 0)
CCM1Q_DATA_ALIAS(fcmp_x_test_value_rule, fcmp_x_test_value_rule, 0)
CCM1Q_DATA_ALIAS(fcmp_s_immediate_test_value_rule, fcmp_s_immediate_test_value_rule, 0)
CCM1Q_DATA_ALIAS(fcmp_s_test_value_rule, fcmp_s_test_value_rule, 0)
CCM1Q_DATA_ALIAS(fcmp_d_test_value_rule, fcmp_d_test_value_rule, 0)
CCM1Q_DATA_ALIAS(register_comparison_rules, fcmp_d_test_value_rule, 20)
CCM1Q_DATA_ALIAS(rule_byte_multiply_assign_form, fcmp_d_test_value_rule, 24)
CCM1Q_DATA_ALIAS(word_multiply_assign_value_to_data_register_rule, mul_assign_forms, 0)
CCM1Q_DATA_ALIAS(long_multiply_assign_d1_to_d0_rule, mul_assign_forms, 24)
CCM1Q_DATA_ALIAS(long_multiply_assign_d0_to_d1_rule, mul_assign_forms, 48)
CCM1Q_DATA_ALIAS(single_float_multiply_assign_software_memory_rule, mul_assign_forms, 72)
CCM1Q_DATA_ALIAS(wide_float_multiply_assign_software_memory_rule, mul_assign_forms, 96)
CCM1Q_DATA_ALIAS(mul_assign_rules, mul_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(long_multiply_assign_rule_slot, mul_assign_rules_table, 8)
CCM1Q_DATA_ALIAS(long_multiply_exchanged_operands_rule_slot, mul_assign_rules_table, 12)
CCM1Q_DATA_ALIAS(fmul_x_mul_assign_rule_slot, mul_assign_rules_table, 16)
CCM1Q_DATA_ALIAS(fmul_s_immediate_mul_assign_rule_slot, mul_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(fmul_s_mul_assign_rule_slot, mul_assign_rules_table, 24)
CCM1Q_DATA_ALIAS(fmul_d_mul_assign_rule_slot, fmul_d_mul_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(long_multiply_assign_rules_supplementary_forms, long_multiply_assign_rules_supplementary_forms_padding, 8)
CCM1Q_DATA_ALIAS(fmul_x_mul_assign_rule, fpu_multiply_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fmul_s_immediate_mul_assign_rule, fmul_s_immediate_mul_assign_form, 0)
CCM1Q_DATA_ALIAS(fmul_s_mul_assign_rule, fmul_s_mul_assign_rule, 0)
CCM1Q_DATA_ALIAS(fmul_d_mul_assign_rule, fmul_d_mul_assign_rule, 0)
