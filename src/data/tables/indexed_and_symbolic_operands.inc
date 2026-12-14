/* Indexed addresses, symbolic operands and byte-level operations. */

static SdsInstructionRule *signed_byte_with_third_long_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_with_third_long_constant_operand_rules_table) = {
    &signed_byte_with_third_long_constant_rule,
    0
};
static SdsInstructionRule *operand_alternatives_rules[] CCM1Q_DATA_AT(operand_alternatives_rules) = {
    &signed_word_with_next_long_constant_rule,
    &signed_word_symbol_rule,
    &use_signed_word_symbol_as_long_rule,
    0
};
static SdsInstructionRule *word_symbol_or_third_long_displacement_rules_table[] CCM1Q_DATA_AT(word_symbol_or_third_long_displacement_rules_table) = {
    &signed_word_with_third_long_constant_rule,
    &signed_word_symbol_rule,
    &use_signed_word_symbol_as_long_rule,
    0
};
static SdsInstructionRule *signed_seven_bits_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_seven_bits_constant_operand_rules_table) = {
    &signed_seven_bits_constant_rule,
    0
};
static SdsInstructionRule *signed_six_bits_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_six_bits_constant_operand_rules_table) = {
    &signed_six_bits_constant_rule,
    0
};
static SdsInstructionRule *signed_five_bits_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_five_bits_constant_operand_rules_table) = {
    &signed_five_bits_constant_rule,
    0
};
static SdsInstructionRule *one_through_eight_constant_operand_rules_table[] CCM1Q_DATA_AT(one_through_eight_constant_operand_rules_table) = {
    &one_through_eight_constant_rule,
    0
};
static SdsInstructionRule *adjusted_minus_eight_through_minus_one_constant_operand_rules_table[] CCM1Q_DATA_AT(adjusted_minus_eight_through_minus_one_constant_operand_rules_table) = {
    &adjusted_minus_eight_through_minus_one_constant_rule,
    0
};
static SdsInstructionRule *one_through_sixteen_constant_operand_rules_table[] CCM1Q_DATA_AT(one_through_sixteen_constant_operand_rules_table) = {
    &one_through_sixteen_constant_rule,
    0
};
static SdsInstructionRule *one_through_thirty_two_constant_operand_rules_table[] CCM1Q_DATA_AT(one_through_thirty_two_constant_operand_rules_table) = {
    &rule_operand_constant_form,
    0
};
static SdsInstructionRule *float_zero_constant_operand_rules_table[] CCM1Q_DATA_AT(float_zero_constant_operand_rules_table) = {
    &float_zero_constant_rule,
    0
};
static SdsInstructionRule *float_one_constant_operand_rules_table[] CCM1Q_DATA_AT(float_one_constant_operand_rules_table) = {
    &float_one_constant_rule,
    0
};
static SdsInstructionRule *float_exact_single_constant_operand_rules_table[] CCM1Q_DATA_AT(float_exact_single_constant_operand_rules_table) = {
    &float_exact_single_constant_rule,
    0
};
static SdsInstructionRule *operand_constant_rules[] CCM1Q_DATA_AT(operand_constant_rules) = {
    &rule_single_float_constant_form,
    0
};
static SdsInstructionRule *wide_float_immediate_constant_operand_rules_table[] CCM1Q_DATA_AT(wide_float_immediate_constant_operand_rules_table) = {
    &rule_wide_float_constant_form,
    0
};
static SdsInstructionRule *byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(byte_set_bit_constant_operand_rules_table) = {
    &byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *word_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_set_bit_constant_operand_rules_table) = {
    &word_set_bit_constant_rule,
    0
};
static SdsInstructionRule *word_low_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_low_byte_set_bit_constant_operand_rules_table) = {
    &word_low_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *word_high_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_high_byte_set_bit_constant_operand_rules_table) = {
    &word_high_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *long_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_set_bit_constant_operand_rules_table) = {
    &long_set_bit_constant_rule,
    0
};
static SdsInstructionRule *long_low_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_low_byte_set_bit_constant_operand_rules_table) = {
    &long_low_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *long_second_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_second_byte_set_bit_constant_operand_rules_table) = {
    &long_second_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *long_third_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_third_byte_set_bit_constant_operand_rules_table) = {
    &long_third_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *long_high_byte_set_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_high_byte_set_bit_constant_operand_rules_table) = {
    &long_high_byte_set_bit_constant_rule,
    0
};
static SdsInstructionRule *byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(byte_clear_bit_constant_operand_rules_table) = {
    &byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *word_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_clear_bit_constant_operand_rules_table) = {
    &word_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *word_low_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_low_byte_clear_bit_constant_operand_rules_table) = {
    &word_low_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *word_high_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(word_high_byte_clear_bit_constant_operand_rules_table) = {
    &word_high_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *long_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_clear_bit_constant_operand_rules_table) = {
    &long_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *long_low_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_low_byte_clear_bit_constant_operand_rules_table) = {
    &long_low_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *long_second_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_second_byte_clear_bit_constant_operand_rules_table) = {
    &long_second_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *long_third_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_third_byte_clear_bit_constant_operand_rules_table) = {
    &long_third_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule *long_high_byte_clear_bit_constant_operand_rules_table[] CCM1Q_DATA_AT(long_high_byte_clear_bit_constant_operand_rules_table) = {
    &long_high_byte_clear_bit_constant_rule,
    0
};
static SdsInstructionRule address_postincrement_forms[] CCM1Q_DATA_AT(address_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DECREMENT_IN_PLACE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, lz_template),
};
static const void * postincrement_operand_choices CCM1Q_DATA_AT(postincrement_operand_choices) = &compiler_rule_address_postincrement_forms;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule addition_assign_before_postincrement_forms[] CCM1Q_DATA_AT(addition_assign_before_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, two_constant_operand_rules, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, four_constant_operand_rules, ref_left_operand_template),
};
static SdsInstructionRule add_assign_supplementary_forms[] CCM1Q_DATA_AT(add_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, eight_constant_operand_rules, ref_left_operand_template),
};
static SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_assign_word_or_long_integers_and_pointers_operand_rules_table) = {
    &increment_address_by_byte_rule,
    0
};
static SdsInstructionRule *increment_address_by_word_operand_rules_table[] CCM1Q_DATA_AT(increment_address_by_word_operand_rules_table) = {
    &increment_address_by_word_rule,
    0
};
static SdsInstructionRule *increment_address_by_long_operand_rules_table[] CCM1Q_DATA_AT(increment_address_by_long_operand_rules_table) = {
    &increment_address_by_long_rule,
    0
};
static SdsInstructionRule *add_assign_operand_supplementary_table[] CCM1Q_DATA_AT(add_assign_operand_supplementary_table) = {
    &rule_add_assign_supplementary_forms,
    0
};
static SdsInstructionRule addition_with_postincrement_forms[] CCM1Q_DATA_AT(addition_with_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_assign_word_or_long_integers_and_pointers_operand_rules, adjusted_minus_one_constant_operand_rules, lz_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         increment_address_by_word_operand_rules, adjusted_minus_two_constant_operand_rules, lz_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         increment_address_by_long_operand_rules, adjusted_minus_four_constant_operand_rules, lz_template),
};
static SdsInstructionRule add_supplementary_forms[] CCM1Q_DATA_AT(add_supplementary_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_eight_to_address_register_operand_rules, adjusted_minus_eight_constant_operand_rules, lz_template),
};
static SdsInstructionRule *add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table) = {
    &postincrement_byte_address_rule,
    &compiler_rule_address_postincrement_forms,
    0
};
static uint8_t add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *word_postincrement_operand_rules_table[] CCM1Q_DATA_AT(word_postincrement_operand_rules_table) = {
    &postincrement_word_address_rule,
    &compiler_rule_address_postincrement_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_add_or_decrement_in_place_rules[] CCM1Q_DATA_AT(operand_add_or_decrement_in_place_rules) = {
    &postincrement_long_address_rule,
    &compiler_rule_address_postincrement_forms,
    0
};
static uint8_t operand_add_or_decrement_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_add_or_decrement_in_place_rules_alignment) = {0};
static SdsInstructionRule *add_operand_supplementary_table[] CCM1Q_DATA_AT(add_operand_supplementary_table) = {
    &rule_add_supplementary_forms,
    &compiler_rule_address_postincrement_forms,
    0
};
static uint8_t add_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(add_operand_supplementary_table_padding) = {0};
static SdsInstructionRule address_predecrement_forms[] CCM1Q_DATA_AT(address_predecrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INCREMENT_IN_PLACE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, lz_0_template),
};
static const void * predecrement_operand_choices CCM1Q_DATA_AT(predecrement_operand_choices) = &compiler_rule_address_predecrement_forms;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule addition_assign_with_predecrement_forms[] CCM1Q_DATA_AT(addition_assign_with_predecrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, adjusted_minus_one_constant_operand_rules, lz_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, adjusted_minus_two_constant_operand_rules, lz_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, adjusted_minus_four_constant_operand_rules, lz_0_template),
};
static SdsInstructionRule predecrement_double_address_form[] CCM1Q_DATA_AT(predecrement_double_address_form) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, adjusted_minus_eight_constant_operand_rules, lz_0_template),
};
static SdsInstructionRule *add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table) = {
    &predecrement_byte_address_rule,
    &compiler_rule_address_predecrement_forms,
    0
};
static uint8_t add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *word_predecrement_operand_rules_table[] CCM1Q_DATA_AT(word_predecrement_operand_rules_table) = {
    &predecrement_word_address_rule,
    &compiler_rule_address_predecrement_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_add_assign_or_increment_in_place_rules[] CCM1Q_DATA_AT(operand_add_assign_or_increment_in_place_rules) = {
    &predecrement_long_address_rule,
    &compiler_rule_address_predecrement_forms,
    0
};
static uint8_t operand_add_assign_or_increment_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_add_assign_or_increment_in_place_rules_alignment) = {0};
static SdsInstructionRule *double_predecrement_operand_rules_table[] CCM1Q_DATA_AT(double_predecrement_operand_rules_table) = {
    &predecrement_double_address_rule,
    &compiler_rule_address_predecrement_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_decrement_in_place_or_increment_in_place_rules[] CCM1Q_DATA_AT(operand_decrement_in_place_or_increment_in_place_rules) = {
    &compiler_rule_address_postincrement_forms,
    &compiler_rule_address_predecrement_forms,
    0
};
static uint8_t operand_decrement_in_place_or_increment_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_decrement_in_place_or_increment_in_place_rules_alignment) = {0};
static SdsInstructionRule displacement_plus_base_forms[] CCM1Q_DATA_AT(displacement_plus_base_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, operand_integers_and_pointers_operand_rules, rl_template),
};
static SdsInstructionRule *base_displacement_operand_rules_table[] CCM1Q_DATA_AT(base_displacement_operand_rules_table) = {
    &rule_displacement_plus_base_forms,
    0
};
CCM1Q_ZERO_SPAN(8);
static SdsInstructionRule address_register_plus_displacement_form[] CCM1Q_DATA_AT(address_register_plus_displacement_form) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, word_symbol_or_adjacent_long_displacement_rules, r_l_template),
};
static SdsInstructionRule *suppressed_base_index_operand_rules_table[] CCM1Q_DATA_AT(suppressed_base_index_operand_rules_table) = {
    &rule_operand_add_form,
    0
};
static SdsInstructionRule displacement_plus_register_forms[] CCM1Q_DATA_AT(displacement_plus_register_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, word_symbol_or_third_long_displacement_rules, rl_1_template),
};
static SdsInstructionRule *register_displacement_operand_rules_table[] CCM1Q_DATA_AT(register_displacement_operand_rules_table) = {
    &rule_displacement_plus_register_forms,
    0
};
static SdsInstructionRule immediate_displacement_addition_forms[] CCM1Q_DATA_AT(immediate_displacement_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         a6_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, rl_2_template),
};
static SdsInstructionRule *immediate_displacement_operand_rules_table[] CCM1Q_DATA_AT(immediate_displacement_operand_rules_table) = {
    &rule_immediate_displacement_addition_forms,
    0
};
static SdsInstructionRule indexed_add_displacement_rule CCM1Q_DATA_AT(indexed_add_displacement_rule) =
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, r_l_8);
static SdsInstructionRule delegate_integers_and_pointers_forms[] CCM1Q_DATA_AT(delegate_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, 0, lw_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules, 0, ll_template),
};
static SdsInstructionRule *delegate_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_integers_and_pointers_operand_rules_table) = {
    &word_index_operand_rule,
    &long_index_operand_rule,
    0
};
static SdsInstructionRule *scaled_index_delegate_rule_slot_storage CCM1Q_DATA_AT(scaled_index_delegate_rule_slot_storage) = 0;
static SdsInstructionRule *long_scale_by_two_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_two_rule_slot_storage) = 0;
static SdsInstructionRule *long_scale_by_four_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_four_rule_slot_storage) = 0;
static SdsInstructionRule *long_scale_by_eight_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_eight_rule_slot_storage) = 0;
static SdsInstructionRule *long_scaled_index_identity_rule_slot_storage CCM1Q_DATA_AT(long_scaled_index_identity_rule_slot_storage) = 0;
static uint8_t scaled_index_forms_supplementary_forms_padding[8] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms_padding) = {0};
static SdsInstructionRule scaled_index_forms_supplementary_forms[] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, l_w_2_template),
};
static SdsInstructionRule word_index_scale_by_four_rule[] CCM1Q_DATA_AT(word_index_scale_by_four_rule) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, two_constant_operand_rules, l_w_4_template),
};
static SdsInstructionRule word_scale_by_eight_rule CCM1Q_DATA_AT(word_scale_by_eight_rule) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, three_constant_operand_rules, l_w_8);
static SdsInstructionRule long_scale_by_two_rule CCM1Q_DATA_AT(long_scale_by_two_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, l_l_2);
static SdsInstructionRule long_scale_by_four_rule CCM1Q_DATA_AT(long_scale_by_four_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         delegate_longs_and_pointers_operand_rules, two_constant_operand_rules, l_l_4);
static SdsInstructionRule long_scale_by_eight_rule CCM1Q_DATA_AT(long_scale_by_eight_rule) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         delegate_longs_and_pointers_operand_rules, three_constant_operand_rules, l_l_8);
static SdsInstructionRule word_index_with_double_displacement_form[] CCM1Q_DATA_AT(word_index_with_double_displacement_form) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, signed_seven_bits_constant_operand_rules, operand_2_r_l_template),
};
static SdsInstructionRule word_index_with_quadruple_displacement_form[] CCM1Q_DATA_AT(word_index_with_quadruple_displacement_form) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, signed_six_bits_constant_operand_rules, operand_4_r_l_template),
};
static SdsInstructionRule word_index_with_octuple_displacement_form[] CCM1Q_DATA_AT(word_index_with_octuple_displacement_form) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, signed_five_bits_constant_operand_rules, operand_8_r_l_template),
};
static SdsInstructionRule *word_index_double_displacement_operand_rules_table[] CCM1Q_DATA_AT(word_index_double_displacement_operand_rules_table) = {
    &word_index_with_double_displacement_rule,
    0
};
static SdsInstructionRule *word_index_quadruple_displacement_operand_rules_table[] CCM1Q_DATA_AT(word_index_quadruple_displacement_operand_rules_table) = {
    &word_index_with_quadruple_displacement_rule,
    0
};
static SdsInstructionRule *word_index_octuple_displacement_operand_rules_table[] CCM1Q_DATA_AT(word_index_octuple_displacement_operand_rules_table) = {
    &word_index_with_octuple_displacement_rule,
    0
};
static SdsInstructionRule convert_supplementary_forms[] CCM1Q_DATA_AT(convert_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         word_index_double_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule use_word_index_scaled_by_four_as_long_form[] CCM1Q_DATA_AT(use_word_index_scaled_by_four_as_long_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         word_index_quadruple_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule use_word_index_scaled_by_eight_as_long_form[] CCM1Q_DATA_AT(use_word_index_scaled_by_eight_as_long_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         word_index_octuple_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms[] CCM1Q_DATA_AT(delegate_supplementary_forms) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_index_double_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule word_index_quadruple_displacement_delegate_form[] CCM1Q_DATA_AT(word_index_quadruple_displacement_delegate_form) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_index_quadruple_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule word_index_octuple_displacement_delegate_form[] CCM1Q_DATA_AT(word_index_octuple_displacement_delegate_form) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_index_octuple_displacement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_operand_supplementary_table[] CCM1Q_DATA_AT(convert_operand_supplementary_table) = {
    &rule_convert_supplementary_forms,
    &rule_delegate_supplementary_forms,
    0
};
static uint8_t convert_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(convert_operand_supplementary_table_padding) = {0};
static SdsInstructionRule *scaled_word_index_by_four_operand_rules_table[] CCM1Q_DATA_AT(scaled_word_index_by_four_operand_rules_table) = {
    &use_word_index_scaled_by_four_as_long_rule,
    &signed_word_via_word_index_with_quadruple_displacement_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *scaled_word_index_by_eight_operand_rules_table[] CCM1Q_DATA_AT(scaled_word_index_by_eight_operand_rules_table) = {
    &use_word_index_scaled_by_eight_as_long_rule,
    &signed_word_via_word_index_with_octuple_displacement_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule shift_left_supplementary_forms[] CCM1Q_DATA_AT(shift_left_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         word_displacement_conversion_or_delegate_rules, constant_integers_and_pointers_operand_rules, l_1_l_2_w_2_template),
};
static SdsInstructionRule displacement_with_word_index_scaled_by_four_form[] CCM1Q_DATA_AT(displacement_with_word_index_scaled_by_four_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         scaled_word_index_by_four_operand_rules, two_constant_operand_rules, l_1_l_2_w_4_template),
};
static SdsInstructionRule displacement_with_word_index_scaled_by_eight_form[] CCM1Q_DATA_AT(displacement_with_word_index_scaled_by_eight_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         scaled_word_index_by_eight_operand_rules, three_constant_operand_rules, l_1_l_2_w_8_template),
};
static SdsInstructionRule long_index_with_double_displacement_form[] CCM1Q_DATA_AT(long_index_with_double_displacement_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, signed_seven_bits_constant_operand_rules, operand_2_r_l_template_2),
};
static SdsInstructionRule long_index_with_quadruple_displacement_form[] CCM1Q_DATA_AT(long_index_with_quadruple_displacement_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, signed_six_bits_constant_operand_rules, operand_4_r_l_template_2),
};
static SdsInstructionRule long_index_with_octuple_displacement_form[] CCM1Q_DATA_AT(long_index_with_octuple_displacement_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, signed_five_bits_constant_operand_rules, operand_8_r_l_template_2),
};
static SdsInstructionRule *long_index_double_displacement_operand_rules_table[] CCM1Q_DATA_AT(long_index_double_displacement_operand_rules_table) = {
    &long_index_with_double_displacement_rule,
    0
};
static SdsInstructionRule *long_index_quadruple_displacement_operand_rules_table[] CCM1Q_DATA_AT(long_index_quadruple_displacement_operand_rules_table) = {
    &long_index_with_quadruple_displacement_rule,
    0
};
static SdsInstructionRule *long_index_octuple_displacement_operand_rules_table[] CCM1Q_DATA_AT(long_index_octuple_displacement_operand_rules_table) = {
    &long_index_with_octuple_displacement_rule,
    0
};
static SdsInstructionRule displacement_with_long_index_scaled_by_two_form[] CCM1Q_DATA_AT(displacement_with_long_index_scaled_by_two_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         long_index_double_displacement_operand_rules, constant_integers_and_pointers_operand_rules, l_1_l_2_l_2_template),
};
static SdsInstructionRule displacement_with_long_index_scaled_by_four_form[] CCM1Q_DATA_AT(displacement_with_long_index_scaled_by_four_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         long_index_quadruple_displacement_operand_rules, two_constant_operand_rules, l_1_l_2_l_4_template),
};
static SdsInstructionRule displacement_with_long_index_scaled_by_eight_form[] CCM1Q_DATA_AT(displacement_with_long_index_scaled_by_eight_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         long_index_octuple_displacement_operand_rules, three_constant_operand_rules, l_1_l_2_l_8_template),
};
static SdsInstructionRule *shift_left_operand_supplementary_table[] CCM1Q_DATA_AT(shift_left_operand_supplementary_table) = {
    &rule_shift_left_supplementary_forms,
    &displacement_with_word_index_scaled_by_four_rule,
    &displacement_with_word_index_scaled_by_eight_rule,
    &displacement_with_long_index_scaled_by_two_rule,
    &displacement_with_long_index_scaled_by_four_rule,
    &displacement_with_long_index_scaled_by_eight_rule,
    0
};
static uint8_t shift_left_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_left_operand_supplementary_table_padding) = {0};
static SdsInstructionRule index_with_byte_displacement_form[] CCM1Q_DATA_AT(index_with_byte_displacement_form) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, signed_byte_constant_operand_rules, r_l_template_2),
};
static SdsInstructionRule delegate_word_or_long_integers_and_pointers_forms[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_integers_and_pointers_operand_rules, 0, a0_l_template),
};
static SdsInstructionRule displacement_with_scaled_index_rule[] CCM1Q_DATA_AT(displacement_with_scaled_index_rule) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         scaled_index_with_displacement_operand_rules, 0, scaled_index_displacement_template),
};
static SdsInstructionRule *index_with_byte_displacement_operand_rules_table[] CCM1Q_DATA_AT(index_with_byte_displacement_operand_rules_table) = {
    &index_with_byte_displacement_rule,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule displacement_plus_suppressed_base_index_forms[] CCM1Q_DATA_AT(displacement_plus_suppressed_base_index_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, signed_byte_with_next_long_constant_operand_rules, rl_5_template),
};
static SdsInstructionRule *suppressed_base_index_with_adjacent_long_operand_rules_table[] CCM1Q_DATA_AT(suppressed_base_index_with_adjacent_long_operand_rules_table) = {
    &rule_displacement_plus_suppressed_base_index_forms,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule index_with_third_long_byte_displacement_form[] CCM1Q_DATA_AT(index_with_third_long_byte_displacement_form) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, signed_byte_with_third_long_constant_operand_rules, r_l_template_3),
};
static SdsInstructionRule *index_with_third_long_byte_displacement_operand_rules_table[] CCM1Q_DATA_AT(index_with_third_long_byte_displacement_operand_rules_table) = {
    &index_with_third_long_byte_displacement_rule,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule displacement_plus_base_with_index_choice_forms[] CCM1Q_DATA_AT(displacement_plus_base_with_index_choice_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, signed_byte_constant_operand_rules, rl_7_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, 0, a0_l_0_template),
};
static SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table) = {
    &base_with_byte_displacement_rule,
    &base_with_zero_displacement_rule,
    0
};
static uint8_t add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule displacement_plus_base_with_suppressed_index_forms[] CCM1Q_DATA_AT(displacement_plus_base_with_suppressed_index_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, signed_byte_with_next_long_constant_operand_rules, rl_8_template),
};
static SdsInstructionRule *suppressed_index_with_adjacent_long_operand_rules_table[] CCM1Q_DATA_AT(suppressed_index_with_adjacent_long_operand_rules_table) = {
    &rule_displacement_plus_base_with_suppressed_index_forms,
    &base_with_zero_displacement_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule base_with_third_long_byte_displacement_form[] CCM1Q_DATA_AT(base_with_third_long_byte_displacement_form) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, signed_byte_with_third_long_constant_operand_rules, r_l_template_4),
};
static SdsInstructionRule *base_with_third_long_byte_displacement_operand_rules_table[] CCM1Q_DATA_AT(base_with_third_long_byte_displacement_operand_rules_table) = {
    &base_with_third_long_byte_displacement_rule,
    &base_with_zero_displacement_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule register_pair_addition_forms[] CCM1Q_DATA_AT(register_pair_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, delegate_integers_and_pointers_operand_rules, lr_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_register_pair_addition_forms,
    0
};
static SdsInstructionRule indexed_addition_with_fallback_forms[] CCM1Q_DATA_AT(indexed_addition_with_fallback_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_or_delegate_word_or_long_integers_and_pointers_operand_rules, delegate_integers_and_pointers_operand_rules, l1_l2_r_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, index_with_byte_displacement_operand_rules, r1_lr2_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         signed_byte_constant_operand_rules, add_word_or_long_integers_and_pointers_operand_rules, lr_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules, 0, a0_l_1_template),
};
static SdsInstructionRule *indexed_displacement_operand_rules_table[] CCM1Q_DATA_AT(indexed_displacement_operand_rules_table) = {
    &left_displacement_and_base_with_right_index_rule,
    &right_displacement_and_index_with_left_base_rule,
    &byte_displacement_with_register_pair_rule,
    0
};
static SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_table) = {
    &zero_displacement_indexed_fallback_rule,
    0
};
static SdsInstructionRule word_indexed_addition_forms[] CCM1Q_DATA_AT(word_indexed_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         suppressed_index_with_adjacent_long_operand_rules, delegate_integers_and_pointers_operand_rules, l1_l2_r_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, suppressed_base_index_with_adjacent_long_operand_rules, r1_lr2_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         signed_byte_with_next_long_constant_operand_rules, add_word_or_long_integers_and_pointers_operand_rules, lr_1_template),
};
static SdsInstructionRule *adjacent_long_indexed_displacement_operand_rules_table[] CCM1Q_DATA_AT(adjacent_long_indexed_displacement_operand_rules_table) = {
    &left_displacement_and_base_with_adjacent_long_index_rule,
    &right_displacement_and_index_with_adjacent_long_base_rule,
    &adjacent_long_byte_displacement_with_register_pair_rule,
    0
};
static SdsInstructionRule *adjacent_long_indexed_fallback_operand_rules_table[] CCM1Q_DATA_AT(adjacent_long_indexed_fallback_operand_rules_table) = {
    &zero_displacement_indexed_fallback_rule,
    0
};
static SdsInstructionRule long_indexed_addition_forms[] CCM1Q_DATA_AT(long_indexed_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         base_with_third_long_byte_displacement_operand_rules, delegate_integers_and_pointers_operand_rules, l1_l2_r_1_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, index_with_third_long_byte_displacement_operand_rules, r1_lr2_1_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         signed_byte_with_third_long_constant_operand_rules, add_word_or_long_integers_and_pointers_operand_rules, lr_2_template),
};
static SdsInstructionRule *third_long_indexed_displacement_operand_rules_table[] CCM1Q_DATA_AT(third_long_indexed_displacement_operand_rules_table) = {
    &left_displacement_and_base_with_third_long_index_rule,
    &right_displacement_and_index_with_third_long_base_rule,
    &third_long_byte_displacement_with_register_pair_rule,
    0
};
static SdsInstructionRule *third_long_indexed_fallback_operand_rules_table[] CCM1Q_DATA_AT(third_long_indexed_fallback_operand_rules_table) = {
    &zero_displacement_indexed_fallback_rule,
    0
};
static SdsInstructionRule symbol_or_constant_words_and_pointers_forms[] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, a0_w_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_WORD_WITH_SIGN, 0,
         0, 0, a0_w_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_WORD_WITH_SIGN, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_LONG, 0,
         0, 0, empty_template_3),
};
static const void * symbol_and_constant_operand_choices[2] CCM1Q_DATA_AT(symbol_and_constant_operand_choices) = { &absolute_word_symbol_rule, &word_effective_address_constant_rule };
CCM1Q_ZERO_SPAN(8);
static SdsInstructionRule *word_sized_symbol_or_constant_rules_table[] CCM1Q_DATA_AT(word_sized_symbol_or_constant_rules_table) = {
    &word_symbol_rule,
    &word_sized_constant_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_symbol_or_constant_rules[] CCM1Q_DATA_AT(operand_symbol_or_constant_rules) = {
    &long_immediate_symbol_rule,
    &long_sized_constant_rule,
    0
};
static uint8_t operand_symbol_or_constant_rules_alignment[4] CCM1Q_DATA_AT(operand_symbol_or_constant_rules_alignment) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(signed_byte_with_third_long_constant_operand_rules, signed_byte_with_third_long_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_symbol_or_adjacent_long_displacement_rules, operand_alternatives_rules, 0)
CCM1Q_DATA_ALIAS(word_symbol_or_third_long_displacement_rules, word_symbol_or_third_long_displacement_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_seven_bits_constant_operand_rules, signed_seven_bits_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_six_bits_constant_operand_rules, signed_six_bits_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_five_bits_constant_operand_rules, signed_five_bits_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(one_through_eight_constant_operand_rules, one_through_eight_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_eight_through_minus_one_constant_operand_rules, adjusted_minus_eight_through_minus_one_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(one_through_sixteen_constant_operand_rules, one_through_sixteen_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(one_through_thirty_two_constant_operand_rules, one_through_thirty_two_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(float_zero_constant_operand_rules, float_zero_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(float_one_constant_operand_rules, float_one_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(float_exact_single_constant_operand_rules, float_exact_single_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(single_float_immediate_constant_operand_rules, operand_constant_rules, 0)
CCM1Q_DATA_ALIAS(wide_float_immediate_constant_operand_rules, wide_float_immediate_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_set_bit_constant_operand_rules, byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_set_bit_constant_operand_rules, word_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_low_byte_set_bit_constant_operand_rules, word_low_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_high_byte_set_bit_constant_operand_rules, word_high_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_set_bit_constant_operand_rules, long_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_low_byte_set_bit_constant_operand_rules, long_low_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_second_byte_set_bit_constant_operand_rules, long_second_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_third_byte_set_bit_constant_operand_rules, long_third_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_high_byte_set_bit_constant_operand_rules, long_high_byte_set_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_clear_bit_constant_operand_rules, byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_clear_bit_constant_operand_rules, word_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_low_byte_clear_bit_constant_operand_rules, word_low_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_high_byte_clear_bit_constant_operand_rules, word_high_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_clear_bit_constant_operand_rules, long_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_low_byte_clear_bit_constant_operand_rules, long_low_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_second_byte_clear_bit_constant_operand_rules, long_second_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_third_byte_clear_bit_constant_operand_rules, long_third_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_high_byte_clear_bit_constant_operand_rules, long_high_byte_clear_bit_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(compiler_rule_address_postincrement_forms, address_postincrement_forms, 0)
CCM1Q_DATA_ALIAS(increment_address_by_byte_rule, addition_assign_before_postincrement_forms, 0)
CCM1Q_DATA_ALIAS(increment_address_by_word_rule, addition_assign_before_postincrement_forms, 24)
CCM1Q_DATA_ALIAS(increment_address_by_long_rule, addition_assign_before_postincrement_forms, 48)
CCM1Q_DATA_ALIAS(rule_add_assign_supplementary_forms, add_assign_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(add_assign_word_or_long_integers_and_pointers_operand_rules, add_assign_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(increment_address_by_word_operand_rules, increment_address_by_word_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(increment_address_by_long_operand_rules, increment_address_by_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(add_eight_to_address_register_operand_rules, add_assign_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(postincrement_byte_address_rule, addition_with_postincrement_forms, 0)
CCM1Q_DATA_ALIAS(postincrement_word_address_rule, addition_with_postincrement_forms, 24)
CCM1Q_DATA_ALIAS(postincrement_long_address_rule, addition_with_postincrement_forms, 48)
CCM1Q_DATA_ALIAS(rule_add_supplementary_forms, add_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules, add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_postincrement_operand_rules, word_postincrement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_postincrement_operand_rules, operand_add_or_decrement_in_place_rules, 0)
CCM1Q_DATA_ALIAS(double_postincrement_operand_rules, add_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(compiler_rule_address_predecrement_forms, address_predecrement_forms, 0)
CCM1Q_DATA_ALIAS(predecrement_byte_address_rule, addition_assign_with_predecrement_forms, 0)
CCM1Q_DATA_ALIAS(predecrement_word_address_rule, addition_assign_with_predecrement_forms, 24)
CCM1Q_DATA_ALIAS(predecrement_long_address_rule, addition_assign_with_predecrement_forms, 48)
CCM1Q_DATA_ALIAS(predecrement_double_address_rule, predecrement_double_address_form, 0)
CCM1Q_DATA_ALIAS(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules, add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_predecrement_operand_rules, word_predecrement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_predecrement_operand_rules, operand_add_assign_or_increment_in_place_rules, 0)
CCM1Q_DATA_ALIAS(double_predecrement_operand_rules, double_predecrement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(operand_decrement_in_place_or_increment_in_place_rules, operand_decrement_in_place_or_increment_in_place_rules, 0)
CCM1Q_DATA_ALIAS(rule_displacement_plus_base_forms, displacement_plus_base_forms, 0)
CCM1Q_DATA_ALIAS(base_displacement_operand_rules, base_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(add_displacement_rule_slot, base_displacement_operand_rules_table, 4)
CCM1Q_DATA_ALIAS(rule_operand_add_form, address_register_plus_displacement_form, 0)
CCM1Q_DATA_ALIAS(suppressed_base_index_operand_rules, suppressed_base_index_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_displacement_plus_register_forms, displacement_plus_register_forms, 0)
CCM1Q_DATA_ALIAS(register_displacement_operand_rules, register_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_immediate_displacement_addition_forms, immediate_displacement_addition_forms, 0)
CCM1Q_DATA_ALIAS(immediate_displacement_operand_rules, immediate_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indexed_add_displacement_rule, indexed_add_displacement_rule, 0)
CCM1Q_DATA_ALIAS(word_index_operand_rule, delegate_integers_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(long_index_operand_rule, delegate_integers_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(delegate_integers_and_pointers_operand_rules, delegate_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(scaled_index_identity_rule_slot, delegate_integers_and_pointers_operand_rules_table, 4)
CCM1Q_DATA_ALIAS(word_scale_by_eight_rule_slot, delegate_integers_and_pointers_operand_rules_table, 8)
CCM1Q_DATA_ALIAS(scaled_index_delegate_rule_slot, scaled_index_delegate_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(long_scale_by_two_rule_slot, long_scale_by_two_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(long_scale_by_four_rule_slot, long_scale_by_four_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(long_scale_by_eight_rule_slot, long_scale_by_eight_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(long_scaled_index_identity_rule_slot, long_scaled_index_identity_rule_slot_storage, 0)
CCM1Q_DATA_ALIAS(scaled_index_forms_supplementary_forms, scaled_index_forms_supplementary_forms_padding, 8)
CCM1Q_DATA_ALIAS(word_index_scale_by_four_rule, word_index_scale_by_four_rule, 0)
CCM1Q_DATA_ALIAS(word_scale_by_eight_rule, word_scale_by_eight_rule, 0)
CCM1Q_DATA_ALIAS(long_scale_by_two_rule, long_scale_by_two_rule, 0)
CCM1Q_DATA_ALIAS(long_scale_by_four_rule, long_scale_by_four_rule, 0)
CCM1Q_DATA_ALIAS(long_scale_by_eight_rule, long_scale_by_eight_rule, 0)
CCM1Q_DATA_ALIAS(word_index_with_double_displacement_rule, word_index_with_double_displacement_form, 0)
CCM1Q_DATA_ALIAS(word_index_with_quadruple_displacement_rule, word_index_with_quadruple_displacement_form, 0)
CCM1Q_DATA_ALIAS(word_index_with_octuple_displacement_rule, word_index_with_octuple_displacement_form, 0)
CCM1Q_DATA_ALIAS(word_index_double_displacement_operand_rules, word_index_double_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_index_quadruple_displacement_operand_rules, word_index_quadruple_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_index_octuple_displacement_operand_rules, word_index_octuple_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_convert_supplementary_forms, convert_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(use_word_index_scaled_by_four_as_long_rule, use_word_index_scaled_by_four_as_long_form, 0)
CCM1Q_DATA_ALIAS(use_word_index_scaled_by_eight_as_long_rule, use_word_index_scaled_by_eight_as_long_form, 0)
CCM1Q_DATA_ALIAS(rule_delegate_supplementary_forms, delegate_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(signed_word_via_word_index_with_quadruple_displacement_rule, word_index_quadruple_displacement_delegate_form, 0)
CCM1Q_DATA_ALIAS(signed_word_via_word_index_with_octuple_displacement_rule, word_index_octuple_displacement_delegate_form, 0)
CCM1Q_DATA_ALIAS(word_displacement_conversion_or_delegate_rules, convert_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(scaled_word_index_by_four_operand_rules, scaled_word_index_by_four_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(scaled_word_index_by_eight_operand_rules, scaled_word_index_by_eight_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_shift_left_supplementary_forms, scaled_word_index_by_eight_operand_rules_table, 16)
CCM1Q_DATA_ALIAS(displacement_with_word_index_scaled_by_four_rule, displacement_with_word_index_scaled_by_four_form, 0)
CCM1Q_DATA_ALIAS(displacement_with_word_index_scaled_by_eight_rule, displacement_with_word_index_scaled_by_eight_form, 0)
CCM1Q_DATA_ALIAS(long_index_with_double_displacement_rule, long_index_with_double_displacement_form, 0)
CCM1Q_DATA_ALIAS(long_index_with_quadruple_displacement_rule, long_index_with_quadruple_displacement_form, 0)
CCM1Q_DATA_ALIAS(long_index_with_octuple_displacement_rule, long_index_with_octuple_displacement_form, 0)
CCM1Q_DATA_ALIAS(long_index_double_displacement_operand_rules, long_index_double_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_index_quadruple_displacement_operand_rules, long_index_quadruple_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_index_octuple_displacement_operand_rules, long_index_octuple_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(displacement_with_long_index_scaled_by_two_rule, displacement_with_long_index_scaled_by_two_form, 0)
CCM1Q_DATA_ALIAS(displacement_with_long_index_scaled_by_four_rule, displacement_with_long_index_scaled_by_four_form, 0)
CCM1Q_DATA_ALIAS(displacement_with_long_index_scaled_by_eight_rule, displacement_with_long_index_scaled_by_eight_form, 0)
CCM1Q_DATA_ALIAS(scaled_index_with_displacement_operand_rules, shift_left_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(index_with_byte_displacement_rule, index_with_byte_displacement_form, 0)
CCM1Q_DATA_ALIAS(rule_delegate_word_or_long_integers_and_pointers_forms, delegate_word_or_long_integers_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(displacement_with_scaled_index_rule, displacement_with_scaled_index_rule, 0)
CCM1Q_DATA_ALIAS(index_with_byte_displacement_operand_rules, index_with_byte_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(scaled_index_displacement_rule_slot, index_with_byte_displacement_operand_rules_table, 4)
CCM1Q_DATA_ALIAS(word_or_long_index_delegate_rule_slot, index_with_byte_displacement_operand_rules_table, 8)
CCM1Q_DATA_ALIAS(rule_displacement_plus_suppressed_base_index_forms, displacement_plus_suppressed_base_index_forms, 0)
CCM1Q_DATA_ALIAS(suppressed_base_index_with_adjacent_long_operand_rules, suppressed_base_index_with_adjacent_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(index_with_third_long_byte_displacement_rule, index_with_third_long_byte_displacement_form, 0)
CCM1Q_DATA_ALIAS(index_with_third_long_byte_displacement_operand_rules, index_with_third_long_byte_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(base_with_byte_displacement_rule, displacement_plus_base_with_index_choice_forms, 0)
CCM1Q_DATA_ALIAS(base_with_zero_displacement_rule, displacement_plus_base_with_index_choice_forms, 24)
CCM1Q_DATA_ALIAS(add_or_delegate_word_or_long_integers_and_pointers_operand_rules, add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_displacement_plus_base_with_suppressed_index_forms, displacement_plus_base_with_suppressed_index_forms, 0)
CCM1Q_DATA_ALIAS(suppressed_index_with_adjacent_long_operand_rules, suppressed_index_with_adjacent_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(base_with_third_long_byte_displacement_rule, base_with_third_long_byte_displacement_form, 0)
CCM1Q_DATA_ALIAS(base_with_third_long_byte_displacement_operand_rules, base_with_third_long_byte_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_register_pair_addition_forms, register_pair_addition_forms, 0)
CCM1Q_DATA_ALIAS(add_word_or_long_integers_and_pointers_operand_rules, add_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(left_displacement_and_base_with_right_index_rule, indexed_addition_with_fallback_forms, 0)
CCM1Q_DATA_ALIAS(right_displacement_and_index_with_left_base_rule, indexed_addition_with_fallback_forms, 24)
CCM1Q_DATA_ALIAS(byte_displacement_with_register_pair_rule, indexed_addition_with_fallback_forms, 48)
CCM1Q_DATA_ALIAS(zero_displacement_indexed_fallback_rule, indexed_addition_with_fallback_forms, 72)
CCM1Q_DATA_ALIAS(indexed_displacement_operand_rules, indexed_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_word_or_long_integers_and_pointers_operand_rules, delegate_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(left_displacement_and_base_with_adjacent_long_index_rule, word_indexed_addition_forms, 0)
CCM1Q_DATA_ALIAS(right_displacement_and_index_with_adjacent_long_base_rule, word_indexed_addition_forms, 24)
CCM1Q_DATA_ALIAS(adjacent_long_byte_displacement_with_register_pair_rule, word_indexed_addition_forms, 48)
CCM1Q_DATA_ALIAS(adjacent_long_indexed_displacement_operand_rules, adjacent_long_indexed_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjacent_long_indexed_fallback_operand_rules, adjacent_long_indexed_fallback_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(left_displacement_and_base_with_third_long_index_rule, long_indexed_addition_forms, 0)
CCM1Q_DATA_ALIAS(right_displacement_and_index_with_third_long_base_rule, long_indexed_addition_forms, 24)
CCM1Q_DATA_ALIAS(third_long_byte_displacement_with_register_pair_rule, long_indexed_addition_forms, 48)
CCM1Q_DATA_ALIAS(third_long_indexed_displacement_operand_rules, third_long_indexed_displacement_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(third_long_indexed_fallback_operand_rules, third_long_indexed_fallback_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(absolute_word_symbol_rule, symbol_or_constant_words_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(word_symbol_rule, symbol_or_constant_words_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(word_effective_address_constant_rule, symbol_or_constant_words_and_pointers_forms, 48)
CCM1Q_DATA_ALIAS(word_sized_constant_rule, symbol_or_constant_words_and_pointers_forms, 72)
CCM1Q_DATA_ALIAS(long_immediate_symbol_rule, symbol_or_constant_words_and_pointers_forms, 96)
CCM1Q_DATA_ALIAS(long_sized_constant_rule, symbol_or_constant_words_and_pointers_forms, 120)
CCM1Q_DATA_ALIAS(word_sized_symbol_or_constant_rules, word_sized_symbol_or_constant_rules_table, 0)
CCM1Q_DATA_ALIAS(long_sized_symbol_or_constant_rules, operand_symbol_or_constant_rules, 0)
