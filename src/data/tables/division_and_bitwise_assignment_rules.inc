/* Division, shift and bitwise assignment rules. */

static SdsInstructionRule div_assign_forms[] CCM1Q_DATA_AT(div_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_unsigned_byte_operand_rules, delegate_unsigned_byte_operand_rules, and_l0xff_land_w0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, unsigned_word_or_pointer_via_word_data_operand_rules, and_l0xffff_ldiv_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, TEMPORARY_INDEX,
         delegate_unsigned_longs_and_pointers_operand_rules, unsigned_long_or_pointer_via_d1_operand_rules, xldivu_y_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, ext_wlext_llext_w_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         signed_word_via_data_register_operand_rules, signed_word_via_word_data_operand_rules, ext_lldivs_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, TEMPORARY_INDEX,
         delegate_signed_long_operand_rules, signed_long_via_d1_operand_rules, xldivs_y_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xndives_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, TEMPORARY_FOUR_PREFERRED_REGISTERS,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xndived_yj2_template),
};
static SdsInstructionRule *div_assign_rules_table[] CCM1Q_DATA_AT(div_assign_rules_table) = {
    &byte_divide_assign_data_register_to_data_register_via_divu_rule,
    &word_divide_assign_value_to_data_register_via_divu_rule,
    &long_divide_assign_d1_to_d0_via_divu_rule,
    &byte_divide_assign_data_register_to_data_register_via_divs_rule,
    &word_divide_assign_value_to_data_register_via_divs_rule,
    &long_divide_assign_d1_to_d0_via_divs_rule,
    &single_float_divide_assign_software_memory_rule,
    &wide_float_divide_assign_software_memory_rule,
    0
};
static SdsInstructionRule *fdiv_d_div_assign_rule_slot CCM1Q_DATA_AT(fdiv_d_div_assign_rule_slot) = 0;
CCM1Q_ZERO_SPAN(8);
static SdsInstructionRule divide_assign_alternative_supplementary_forms[] CCM1Q_DATA_AT(divide_assign_alternative_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, extb_l_l_ext_w_r_divs_w_r_l_template),
};
static SdsInstructionRule unsigned_long_divide_in_place_rule[] CCM1Q_DATA_AT(unsigned_long_divide_in_place_rule) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, unsigned_long_or_pointer_via_long_data_operand_rules, divu_l_r_l_template),
};
static SdsInstructionRule signed_long_divide_in_place_rule[] CCM1Q_DATA_AT(signed_long_divide_in_place_rule) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         signed_long_via_data_register_operand_rules, signed_long_via_long_data_operand_rules, divs_l_r_l_template),
};
static SdsInstructionRule fpu_divide_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_divide_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fdiv_x_r_l_template),
};
static SdsInstructionRule fdiv_s_immediate_div_assign_form[] CCM1Q_DATA_AT(fdiv_s_immediate_div_assign_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         floating_register_operand_rules, float_exact_single_constant_operand_rules, fdiv_s_r_l_template),
};
static SdsInstructionRule fdiv_s_div_assign_rule CCM1Q_DATA_AT(fdiv_s_div_assign_rule) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         floating_register_operand_rules, single_float_source_operand_rules, fdiv_s_r_l_2);
static SdsInstructionRule fdiv_d_div_assign_rule CCM1Q_DATA_AT(fdiv_d_div_assign_rule) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         floating_register_operand_rules, wide_float_source_operand_rules, fdiv_d_r_l);
static SdsInstructionRule remainder_assign_forms[] CCM1Q_DATA_AT(remainder_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_unsigned_byte_operand_rules, delegate_unsigned_byte_operand_rules, and_l0xff_land_w0_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, unsigned_word_or_pointer_via_word_data_operand_rules, and_l0xffff_ldiv_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, TEMPORARY_INDEX,
         delegate_unsigned_longs_and_pointers_operand_rules, unsigned_long_or_pointer_via_d1_operand_rules, xlmodu_y_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, ext_wlext_llext_w_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         signed_word_via_data_register_operand_rules, signed_word_via_word_data_operand_rules, ext_lldivs_wrlsw_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, TEMPORARY_INDEX,
         delegate_signed_long_operand_rules, signed_long_via_d1_operand_rules, xlmods_y_template),
};
static SdsInstructionRule *remainder_assign_rules_table[] CCM1Q_DATA_AT(remainder_assign_rules_table) = {
    &byte_remainder_assign_data_register_to_data_register_via_divu_rule,
    &word_remainder_assign_value_to_data_register_via_divu_rule,
    &long_remainder_assign_d1_to_d0_using_xlmodu_y_rule,
    &byte_remainder_assign_data_register_to_data_register_via_divs_rule,
    &word_remainder_assign_value_to_data_register_via_divs_rule,
    &long_remainder_assign_d1_to_d0_using_xlmods_y_rule,
    0
};
static SdsInstructionRule *signed_long_remainder_stack_rule_slot_storage
    CCM1Q_DATA_AT(signed_long_remainder_stack_rule_slot_storage) = 0;
CCM1Q_ZERO_SPAN(8);
static SdsInstructionRule remainder_assign_alternative_supplementary_forms[] CCM1Q_DATA_AT(remainder_assign_alternative_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, extb_l_l_ext_w_r_divs_w_r_l_s_template),
};
static SdsInstructionRule unsigned_long_remainder_in_place_rule[] CCM1Q_DATA_AT(unsigned_long_remainder_in_place_rule) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, TEMPORARY_INTEGER,
         unsigned_long_or_pointer_via_data_register_operand_rules, unsigned_long_or_pointer_via_long_data_operand_rules, divul_l_r_1_l_move_l_1_l_template),
};
static SdsInstructionRule signed_long_remainder_in_place_rule[] CCM1Q_DATA_AT(signed_long_remainder_in_place_rule) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, TEMPORARY_INTEGER,
         signed_long_via_data_register_operand_rules, signed_long_via_long_data_operand_rules, divsl_l_r_1_l_move_l_1_l_template),
};
static SdsInstructionRule unsigned_long_remainder_stack_rule CCM1Q_DATA_AT(unsigned_long_remainder_stack_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, unsigned_long_or_pointer_via_data_register_operand_rules, move_l_r_a7_divul_l_a7_r);
static SdsInstructionRule signed_long_remainder_stack_rule CCM1Q_DATA_AT(signed_long_remainder_stack_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         signed_long_via_data_register_operand_rules, signed_long_via_data_register_operand_rules, move_l_r_a7_divsl_l_a7_r);
static SdsInstructionRule shift_left_assign_forms[] CCM1Q_DATA_AT(shift_left_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsl_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules, add_bll_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, one_through_eight_constant_operand_rules, lsl_brl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsl_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, constant_integers_and_pointers_operand_rules, add_wll_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, one_through_eight_constant_operand_rules, lsl_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, lsl_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsl_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, constant_integers_and_pointers_operand_rules, add_lll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, one_through_eight_constant_operand_rules, lsl_lrl_0_template),
};
static SdsInstructionRule *shift_left_assign_rules_supplementary_table[] CCM1Q_DATA_AT(shift_left_assign_rules_supplementary_table) = {
    &byte_shift_left_assign_data_register_to_data_register_rule,
    &byte_shift_left_assign_one_to_data_register_rule,
    &byte_shift_left_assign_quick_to_data_register_rule,
    &word_shift_left_assign_data_register_to_data_register_rule,
    &word_shift_left_assign_one_to_data_register_rule,
    &word_shift_left_assign_quick_to_data_register_rule,
    &word_shift_left_assign_one_to_indexed_or_direct_memory_rule,
    &long_shift_left_assign_data_register_to_data_register_rule,
    &long_shift_left_assign_one_to_data_register_rule,
    &long_shift_left_assign_quick_to_data_register_rule,
    0
};
static uint8_t shift_left_assign_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_left_assign_rules_supplementary_table_padding) = {0};
static SdsInstructionRule shift_right_assign_supplementary_forms[] CCM1Q_DATA_AT(shift_right_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_byte_operand_rules, compiler_register_integers_and_pointers_operand_rules, asr_b_r_l_template),
};
static SdsInstructionRule shift_right_assign_forms[] CCM1Q_DATA_AT(shift_right_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_byte_operand_rules, one_through_eight_constant_operand_rules, asr_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_byte_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsr_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_byte_operand_rules, one_through_eight_constant_operand_rules, lsr_brl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         signed_word_via_data_register_operand_rules, compiler_register_integers_and_pointers_operand_rules, asr_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         signed_word_via_data_register_operand_rules, one_through_eight_constant_operand_rules, asr_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         signed_word_via_word_memory_or_auto_update_operand_rules, constant_integers_and_pointers_operand_rules, asr_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsr_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, one_through_eight_constant_operand_rules, lsr_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         unsigned_word_or_pointer_via_word_memory_or_auto_update_operand_rules, constant_integers_and_pointers_operand_rules, lsr_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         signed_long_via_data_register_operand_rules, compiler_register_integers_and_pointers_operand_rules, asr_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         signed_long_via_data_register_operand_rules, one_through_eight_constant_operand_rules, asr_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, compiler_register_integers_and_pointers_operand_rules, lsr_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, one_through_eight_constant_operand_rules, lsr_lrl_0_template),
};
static SdsInstructionRule *shift_right_assign_rules_supplementary_table[] CCM1Q_DATA_AT(shift_right_assign_rules_supplementary_table) = {
    &rule_shift_right_assign_supplementary_forms,
    &byte_shift_right_assign_quick_to_data_register_using_asr_rule,
    &byte_shift_right_assign_data_register_to_data_register_rule,
    &byte_shift_right_assign_quick_to_data_register_using_lsr_rule,
    &word_shift_right_assign_data_register_to_data_register_using_asr_rule,
    &word_shift_right_assign_quick_to_data_register_using_asr_rule,
    &word_shift_right_assign_one_to_memory_using_asr_rule,
    &word_shift_right_assign_data_register_to_data_register_using_lsr_rule,
    &word_shift_right_assign_quick_to_data_register_using_lsr_rule,
    &word_shift_right_assign_one_to_memory_using_lsr_rule,
    &long_shift_right_assign_data_register_to_data_register_using_asr_rule,
    &long_shift_right_assign_quick_to_data_register_using_asr_rule,
    &long_shift_right_assign_data_register_to_data_register_using_lsr_rule,
    &long_shift_right_assign_quick_to_data_register_using_lsr_rule,
    0
};
static uint8_t shift_right_assign_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_right_assign_rules_supplementary_table_padding) = {0};
static SdsInstructionRule and_assign_supplementary_forms[] CCM1Q_DATA_AT(and_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, byte_clear_bit_constant_operand_rules, bclr_rl_template),
};
static SdsInstructionRule and_assign_forms[] CCM1Q_DATA_AT(and_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, byte_logical_operand_rules, and_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         byte_memory_or_auto_update_operand_rules, delegate_byte_integers_operand_rules, and_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, and_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         word_via_data_register_operand_rules, word_clear_bit_constant_operand_rules, bclr_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_low_byte_clear_bit_constant_operand_rules, bclr_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_high_byte_clear_bit_constant_operand_rules, bclr_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, word_data_operand_rules, and_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, word_via_data_register_operand_rules, and_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, and_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         long_via_data_register_operand_rules, long_clear_bit_constant_operand_rules, bclr_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_low_byte_clear_bit_constant_operand_rules, bclr_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_second_byte_clear_bit_constant_operand_rules, bclr_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_third_byte_clear_bit_constant_operand_rules, bclr_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_high_byte_clear_bit_constant_operand_rules, bclr_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, long_data_operand_rules, and_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         long_memory_or_auto_update_operand_rules, long_via_data_register_operand_rules, and_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         long_memory_or_auto_update_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zand_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, and_lrl_template),
};
static SdsInstructionRule *and_assign_rules_table[] CCM1Q_DATA_AT(and_assign_rules_table) = {
    &rule_byte_and_assign_form,
    &byte_and_assign_byte_operand_to_data_register_rule,
    &byte_and_assign_data_register_to_indexed_or_direct_memory_rule,
    &byte_and_assign_byte_immediate_to_data_operand_rule,
    &clear_word_bit_in_data_register_rule,
    &clear_word_low_byte_bit_in_memory_rule,
    &clear_word_high_byte_bit_in_memory_rule,
    &word_and_assign_value_to_data_register_rule,
    &word_and_assign_data_register_to_indexed_or_direct_memory_rule,
    &word_and_assign_immediate_or_symbol_to_data_operand_rule,
    &clear_long_bit_in_data_register_rule,
    &clear_long_low_byte_bit_in_memory_rule,
    &clear_long_second_byte_bit_in_memory_rule,
    &clear_long_third_byte_bit_in_memory_rule,
    &clear_long_high_byte_bit_in_memory_rule,
    &long_and_assign_value_to_data_register_rule,
    &long_and_assign_data_register_to_indexed_or_direct_memory_rule,
    &long_and_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule,
    &long_and_assign_immediate_or_symbol_to_data_operand_rule,
    0
};
static SdsInstructionRule or_assign_forms[] CCM1Q_DATA_AT(or_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, byte_set_bit_constant_operand_rules, bset_rl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, byte_logical_operand_rules, or_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         byte_memory_or_auto_update_operand_rules, delegate_byte_integers_operand_rules, or_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, or_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         word_via_data_register_operand_rules, word_set_bit_constant_operand_rules, bset_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_low_byte_set_bit_constant_operand_rules, bset_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_high_byte_set_bit_constant_operand_rules, bset_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         word_via_data_register_operand_rules, word_data_operand_rules, or_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, word_via_data_register_operand_rules, or_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, or_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         long_via_data_register_operand_rules, long_set_bit_constant_operand_rules, bset_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_low_byte_set_bit_constant_operand_rules, bset_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_second_byte_set_bit_constant_operand_rules, bset_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_third_byte_set_bit_constant_operand_rules, bset_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_high_byte_set_bit_constant_operand_rules, bset_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         long_via_data_register_operand_rules, long_data_operand_rules, or_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         long_memory_or_auto_update_operand_rules, long_via_data_register_operand_rules, or_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         long_memory_or_auto_update_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zor_l1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, or_lrl_template),
};
static SdsInstructionRule *or_assign_rules_table[] CCM1Q_DATA_AT(or_assign_rules_table) = {
    &set_byte_bit_in_memory_or_data_register_rule,
    &byte_or_assign_byte_operand_to_data_register_rule,
    &byte_or_assign_data_register_to_indexed_or_direct_memory_rule,
    &byte_or_assign_byte_immediate_to_data_operand_rule,
    &set_word_bit_in_data_register_rule,
    &set_word_low_byte_bit_in_memory_rule,
    &set_word_high_byte_bit_in_memory_rule,
    &word_or_assign_value_to_data_register_rule,
    &word_or_assign_data_register_to_indexed_or_direct_memory_rule,
    &word_or_assign_immediate_or_symbol_to_data_operand_rule,
    &set_long_bit_in_data_register_rule,
    &set_long_low_byte_bit_in_memory_rule,
    &set_long_second_byte_bit_in_memory_rule,
    &set_long_third_byte_bit_in_memory_rule,
    &set_long_high_byte_bit_in_memory_rule,
    &long_or_assign_value_to_data_register_rule,
    &long_or_assign_data_register_to_indexed_or_direct_memory_rule,
    &long_or_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule,
    &long_or_assign_immediate_or_symbol_to_data_operand_rule,
    0
};
static SdsInstructionRule xor_assign_forms[] CCM1Q_DATA_AT(xor_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, byte_set_bit_constant_operand_rules, bchg_rl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, delegate_byte_integers_operand_rules, eor_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, eor_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         word_via_data_register_operand_rules, word_set_bit_constant_operand_rules, bchg_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_low_byte_set_bit_constant_operand_rules, bchg_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         word_via_adjacent_long_memory_operand_rules, word_high_byte_set_bit_constant_operand_rules, bchg_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, word_via_data_register_operand_rules, eor_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         word_alterable_data_operand_rules, constant_or_delegate_words_and_pointers_operand_rules, eor_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         long_via_data_register_operand_rules, long_set_bit_constant_operand_rules, bchg_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_low_byte_set_bit_constant_operand_rules, bchg_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_second_byte_set_bit_constant_operand_rules, bchg_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_third_byte_set_bit_constant_operand_rules, bchg_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         long_via_adjacent_long_memory_operand_rules, long_high_byte_set_bit_constant_operand_rules, bchg_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, long_via_data_register_operand_rules, eor_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, TEMPORARY_SPECIAL_REGISTER,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, signed_byte_constant_operand_rules, imoveq_lr1_zeor_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, eor_lrl_template),
};
static SdsInstructionRule *xor_assign_rules_table[] CCM1Q_DATA_AT(xor_assign_rules_table) = {
    &toggle_byte_bit_in_memory_or_data_register_rule,
    &byte_xor_assign_data_register_to_data_operand_rule,
    &byte_xor_assign_byte_immediate_to_data_operand_rule,
    &toggle_word_bit_in_data_register_rule,
    &toggle_word_low_byte_bit_in_memory_rule,
    &toggle_word_high_byte_bit_in_memory_rule,
    &word_xor_assign_data_register_to_data_operand_rule,
    &word_xor_assign_immediate_or_symbol_to_data_operand_rule,
    &toggle_long_bit_in_data_register_rule,
    &toggle_long_low_byte_bit_in_memory_rule,
    &toggle_long_second_byte_bit_in_memory_rule,
    &toggle_long_third_byte_bit_in_memory_rule,
    &toggle_long_high_byte_bit_in_memory_rule,
    &long_xor_assign_data_register_to_data_operand_rule,
    &long_xor_assign_signed_byte_immediate_to_data_operand_rule,
    &long_xor_assign_immediate_or_symbol_to_data_operand_rule,
    0
};
static uint8_t xor_assign_rules_table_alignment[4] CCM1Q_DATA_AT(xor_assign_rules_table_alignment) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(byte_divide_assign_data_register_to_data_register_via_divu_rule, div_assign_forms, 0)
CCM1Q_DATA_ALIAS(word_divide_assign_value_to_data_register_via_divu_rule, div_assign_forms, 24)
CCM1Q_DATA_ALIAS(long_divide_assign_d1_to_d0_via_divu_rule, div_assign_forms, 48)
CCM1Q_DATA_ALIAS(byte_divide_assign_data_register_to_data_register_via_divs_rule, div_assign_forms, 72)
CCM1Q_DATA_ALIAS(word_divide_assign_value_to_data_register_via_divs_rule, div_assign_forms, 96)
CCM1Q_DATA_ALIAS(long_divide_assign_d1_to_d0_via_divs_rule, div_assign_forms, 120)
CCM1Q_DATA_ALIAS(single_float_divide_assign_software_memory_rule, div_assign_forms, 144)
CCM1Q_DATA_ALIAS(wide_float_divide_assign_software_memory_rule, div_assign_forms, 168)
CCM1Q_DATA_ALIAS(div_assign_rules, div_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_divide_rule_slot, div_assign_rules_table, 8)
CCM1Q_DATA_ALIAS(active_rule_table, div_assign_rules_table, 12)
CCM1Q_DATA_ALIAS(signed_long_divide_rule_slot, div_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(fdiv_x_div_assign_rule_slot, div_assign_rules_table, 24)
CCM1Q_DATA_ALIAS(fdiv_s_immediate_div_assign_rule_slot, div_assign_rules_table, 28)
CCM1Q_DATA_ALIAS(fdiv_s_div_assign_rule_slot, div_assign_rules_table, 32)
CCM1Q_DATA_ALIAS(fdiv_d_div_assign_rule_slot, fdiv_d_div_assign_rule_slot, 0)
CCM1Q_DATA_ALIAS(alternate_rule_table, divide_assign_alternative_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_long_divide_in_place_rule, unsigned_long_divide_in_place_rule, 0)
CCM1Q_DATA_ALIAS(signed_long_divide_in_place_rule, signed_long_divide_in_place_rule, 0)
CCM1Q_DATA_ALIAS(fdiv_x_div_assign_rule, fpu_divide_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fdiv_s_immediate_div_assign_rule, fdiv_s_immediate_div_assign_form, 0)
CCM1Q_DATA_ALIAS(fdiv_s_div_assign_rule, fdiv_s_div_assign_rule, 0)
CCM1Q_DATA_ALIAS(fdiv_d_div_assign_rule, fdiv_d_div_assign_rule, 0)
CCM1Q_DATA_ALIAS(byte_remainder_assign_data_register_to_data_register_via_divu_rule, remainder_assign_forms, 0)
CCM1Q_DATA_ALIAS(word_remainder_assign_value_to_data_register_via_divu_rule, remainder_assign_forms, 24)
CCM1Q_DATA_ALIAS(long_remainder_assign_d1_to_d0_using_xlmodu_y_rule, remainder_assign_forms, 48)
CCM1Q_DATA_ALIAS(byte_remainder_assign_data_register_to_data_register_via_divs_rule, remainder_assign_forms, 72)
CCM1Q_DATA_ALIAS(word_remainder_assign_value_to_data_register_via_divs_rule, remainder_assign_forms, 96)
CCM1Q_DATA_ALIAS(long_remainder_assign_d1_to_d0_using_xlmods_y_rule, remainder_assign_forms, 120)
CCM1Q_DATA_ALIAS(remainder_assign_rules, remainder_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_remainder_rule_slot, remainder_assign_rules_table, 8)
CCM1Q_DATA_ALIAS(signed_remainder_assignment_rule_slot, remainder_assign_rules_table, 12)
CCM1Q_DATA_ALIAS(signed_long_remainder_rule_slot, remainder_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(unsigned_long_remainder_stack_rule_slot, remainder_assign_rules_table, 24)
CCM1Q_DATA_ALIAS(signed_long_remainder_stack_rule_slot, signed_long_remainder_stack_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(alternate_signed_remainder_assignment_rule, remainder_assign_alternative_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_long_remainder_in_place_rule, unsigned_long_remainder_in_place_rule, 0)
CCM1Q_DATA_ALIAS(signed_long_remainder_in_place_rule, signed_long_remainder_in_place_rule, 0)
CCM1Q_DATA_ALIAS(unsigned_long_remainder_stack_rule, unsigned_long_remainder_stack_rule, 0)
CCM1Q_DATA_ALIAS(signed_long_remainder_stack_rule, signed_long_remainder_stack_rule, 0)
CCM1Q_DATA_ALIAS(byte_shift_left_assign_data_register_to_data_register_rule, shift_left_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_shift_left_assign_one_to_data_register_rule, shift_left_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_shift_left_assign_quick_to_data_register_rule, shift_left_assign_forms, 48)
CCM1Q_DATA_ALIAS(word_shift_left_assign_data_register_to_data_register_rule, shift_left_assign_forms, 72)
CCM1Q_DATA_ALIAS(word_shift_left_assign_one_to_data_register_rule, shift_left_assign_forms, 96)
CCM1Q_DATA_ALIAS(word_shift_left_assign_quick_to_data_register_rule, shift_left_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_shift_left_assign_one_to_indexed_or_direct_memory_rule, shift_left_assign_forms, 144)
CCM1Q_DATA_ALIAS(long_shift_left_assign_data_register_to_data_register_rule, shift_left_assign_forms, 168)
CCM1Q_DATA_ALIAS(long_shift_left_assign_one_to_data_register_rule, shift_left_assign_forms, 192)
CCM1Q_DATA_ALIAS(long_shift_left_assign_quick_to_data_register_rule, shift_left_assign_forms, 216)
CCM1Q_DATA_ALIAS(shift_left_assign_rules, shift_left_assign_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_shift_right_assign_supplementary_forms, shift_left_assign_rules_supplementary_table, 48)
CCM1Q_DATA_ALIAS(byte_shift_right_assign_quick_to_data_register_using_asr_rule, shift_right_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_shift_right_assign_data_register_to_data_register_rule, shift_right_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_shift_right_assign_quick_to_data_register_using_lsr_rule, shift_right_assign_forms, 48)
CCM1Q_DATA_ALIAS(word_shift_right_assign_data_register_to_data_register_using_asr_rule, shift_right_assign_forms, 72)
CCM1Q_DATA_ALIAS(word_shift_right_assign_quick_to_data_register_using_asr_rule, shift_right_assign_forms, 96)
CCM1Q_DATA_ALIAS(word_shift_right_assign_one_to_memory_using_asr_rule, shift_right_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_shift_right_assign_data_register_to_data_register_using_lsr_rule, shift_right_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_shift_right_assign_quick_to_data_register_using_lsr_rule, shift_right_assign_forms, 168)
CCM1Q_DATA_ALIAS(word_shift_right_assign_one_to_memory_using_lsr_rule, shift_right_assign_forms, 192)
CCM1Q_DATA_ALIAS(long_shift_right_assign_data_register_to_data_register_using_asr_rule, shift_right_assign_forms, 216)
CCM1Q_DATA_ALIAS(long_shift_right_assign_quick_to_data_register_using_asr_rule, shift_right_assign_forms, 240)
CCM1Q_DATA_ALIAS(long_shift_right_assign_data_register_to_data_register_using_lsr_rule, shift_right_assign_forms, 264)
CCM1Q_DATA_ALIAS(long_shift_right_assign_quick_to_data_register_using_lsr_rule, shift_right_assign_forms, 288)
CCM1Q_DATA_ALIAS(shift_right_assign_rules, shift_right_assign_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_byte_and_assign_form, shift_right_assign_rules_supplementary_table, 64)
CCM1Q_DATA_ALIAS(byte_and_assign_byte_operand_to_data_register_rule, and_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_and_assign_data_register_to_indexed_or_direct_memory_rule, and_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_and_assign_byte_immediate_to_data_operand_rule, and_assign_forms, 48)
CCM1Q_DATA_ALIAS(clear_word_bit_in_data_register_rule, and_assign_forms, 72)
CCM1Q_DATA_ALIAS(clear_word_low_byte_bit_in_memory_rule, and_assign_forms, 96)
CCM1Q_DATA_ALIAS(clear_word_high_byte_bit_in_memory_rule, and_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_and_assign_value_to_data_register_rule, and_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_and_assign_data_register_to_indexed_or_direct_memory_rule, and_assign_forms, 168)
CCM1Q_DATA_ALIAS(word_and_assign_immediate_or_symbol_to_data_operand_rule, and_assign_forms, 192)
CCM1Q_DATA_ALIAS(clear_long_bit_in_data_register_rule, and_assign_forms, 216)
CCM1Q_DATA_ALIAS(clear_long_low_byte_bit_in_memory_rule, and_assign_forms, 240)
CCM1Q_DATA_ALIAS(clear_long_second_byte_bit_in_memory_rule, and_assign_forms, 264)
CCM1Q_DATA_ALIAS(clear_long_third_byte_bit_in_memory_rule, and_assign_forms, 288)
CCM1Q_DATA_ALIAS(clear_long_high_byte_bit_in_memory_rule, and_assign_forms, 312)
CCM1Q_DATA_ALIAS(long_and_assign_value_to_data_register_rule, and_assign_forms, 336)
CCM1Q_DATA_ALIAS(long_and_assign_data_register_to_indexed_or_direct_memory_rule, and_assign_forms, 360)
CCM1Q_DATA_ALIAS(long_and_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule, and_assign_forms, 384)
CCM1Q_DATA_ALIAS(long_and_assign_immediate_or_symbol_to_data_operand_rule, and_assign_forms, 408)
CCM1Q_DATA_ALIAS(and_assign_rules, and_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(clear_word_bits_0_to_7_rule_slot, and_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(clear_word_bits_8_to_15_rule_slot, and_assign_rules_table, 24)
CCM1Q_DATA_ALIAS(clear_long_bits_0_to_7_rule_slot, and_assign_rules_table, 44)
CCM1Q_DATA_ALIAS(clear_long_bits_8_to_15_rule_slot, and_assign_rules_table, 48)
CCM1Q_DATA_ALIAS(clear_long_bits_16_to_23_rule_slot, and_assign_rules_table, 52)
CCM1Q_DATA_ALIAS(clear_long_bits_24_to_31_rule_slot, and_assign_rules_table, 56)
CCM1Q_DATA_ALIAS(set_byte_bit_in_memory_or_data_register_rule, or_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_or_assign_byte_operand_to_data_register_rule, or_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_or_assign_data_register_to_indexed_or_direct_memory_rule, or_assign_forms, 48)
CCM1Q_DATA_ALIAS(byte_or_assign_byte_immediate_to_data_operand_rule, or_assign_forms, 72)
CCM1Q_DATA_ALIAS(set_word_bit_in_data_register_rule, or_assign_forms, 96)
CCM1Q_DATA_ALIAS(set_word_low_byte_bit_in_memory_rule, or_assign_forms, 120)
CCM1Q_DATA_ALIAS(set_word_high_byte_bit_in_memory_rule, or_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_or_assign_value_to_data_register_rule, or_assign_forms, 168)
CCM1Q_DATA_ALIAS(word_or_assign_data_register_to_indexed_or_direct_memory_rule, or_assign_forms, 192)
CCM1Q_DATA_ALIAS(word_or_assign_immediate_or_symbol_to_data_operand_rule, or_assign_forms, 216)
CCM1Q_DATA_ALIAS(set_long_bit_in_data_register_rule, or_assign_forms, 240)
CCM1Q_DATA_ALIAS(set_long_low_byte_bit_in_memory_rule, or_assign_forms, 264)
CCM1Q_DATA_ALIAS(set_long_second_byte_bit_in_memory_rule, or_assign_forms, 288)
CCM1Q_DATA_ALIAS(set_long_third_byte_bit_in_memory_rule, or_assign_forms, 312)
CCM1Q_DATA_ALIAS(set_long_high_byte_bit_in_memory_rule, or_assign_forms, 336)
CCM1Q_DATA_ALIAS(long_or_assign_value_to_data_register_rule, or_assign_forms, 360)
CCM1Q_DATA_ALIAS(long_or_assign_data_register_to_indexed_or_direct_memory_rule, or_assign_forms, 384)
CCM1Q_DATA_ALIAS(long_or_assign_signed_byte_immediate_to_indexed_or_direct_memory_rule, or_assign_forms, 408)
CCM1Q_DATA_ALIAS(long_or_assign_immediate_or_symbol_to_data_operand_rule, or_assign_forms, 432)
CCM1Q_DATA_ALIAS(or_assign_rules, or_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(set_word_bits_0_to_7_rule_slot, or_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(set_word_bits_8_to_15_rule_slot, or_assign_rules_table, 24)
CCM1Q_DATA_ALIAS(set_long_bits_0_to_7_rule_slot, or_assign_rules_table, 44)
CCM1Q_DATA_ALIAS(set_long_bits_8_to_15_rule_slot, or_assign_rules_table, 48)
CCM1Q_DATA_ALIAS(set_long_bits_16_to_23_rule_slot, or_assign_rules_table, 52)
CCM1Q_DATA_ALIAS(set_long_bits_24_to_31_rule_slot, or_assign_rules_table, 56)
CCM1Q_DATA_ALIAS(toggle_byte_bit_in_memory_or_data_register_rule, xor_assign_forms, 0)
CCM1Q_DATA_ALIAS(byte_xor_assign_data_register_to_data_operand_rule, xor_assign_forms, 24)
CCM1Q_DATA_ALIAS(byte_xor_assign_byte_immediate_to_data_operand_rule, xor_assign_forms, 48)
CCM1Q_DATA_ALIAS(toggle_word_bit_in_data_register_rule, xor_assign_forms, 72)
CCM1Q_DATA_ALIAS(toggle_word_low_byte_bit_in_memory_rule, xor_assign_forms, 96)
CCM1Q_DATA_ALIAS(toggle_word_high_byte_bit_in_memory_rule, xor_assign_forms, 120)
CCM1Q_DATA_ALIAS(word_xor_assign_data_register_to_data_operand_rule, xor_assign_forms, 144)
CCM1Q_DATA_ALIAS(word_xor_assign_immediate_or_symbol_to_data_operand_rule, xor_assign_forms, 168)
CCM1Q_DATA_ALIAS(toggle_long_bit_in_data_register_rule, xor_assign_forms, 192)
CCM1Q_DATA_ALIAS(toggle_long_low_byte_bit_in_memory_rule, xor_assign_forms, 216)
CCM1Q_DATA_ALIAS(toggle_long_second_byte_bit_in_memory_rule, xor_assign_forms, 240)
CCM1Q_DATA_ALIAS(toggle_long_third_byte_bit_in_memory_rule, xor_assign_forms, 264)
CCM1Q_DATA_ALIAS(toggle_long_high_byte_bit_in_memory_rule, xor_assign_forms, 288)
CCM1Q_DATA_ALIAS(long_xor_assign_data_register_to_data_operand_rule, xor_assign_forms, 312)
CCM1Q_DATA_ALIAS(long_xor_assign_signed_byte_immediate_to_data_operand_rule, xor_assign_forms, 336)
CCM1Q_DATA_ALIAS(long_xor_assign_immediate_or_symbol_to_data_operand_rule, xor_assign_forms, 360)
CCM1Q_DATA_ALIAS(xor_assign_rules, xor_assign_rules_table, 0)
CCM1Q_DATA_ALIAS(toggle_word_bits_0_to_7_rule_slot, xor_assign_rules_table, 16)
CCM1Q_DATA_ALIAS(toggle_word_bits_8_to_15_rule_slot, xor_assign_rules_table, 20)
CCM1Q_DATA_ALIAS(toggle_long_bits_0_to_7_rule_slot, xor_assign_rules_table, 36)
CCM1Q_DATA_ALIAS(toggle_long_bits_8_to_15_rule_slot, xor_assign_rules_table, 40)
CCM1Q_DATA_ALIAS(toggle_long_bits_16_to_23_rule_slot, xor_assign_rules_table, 44)
CCM1Q_DATA_ALIAS(toggle_long_bits_24_to_31_rule_slot, xor_assign_rules_table, 48)
