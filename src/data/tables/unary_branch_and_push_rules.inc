/* Unary operators, pushes, bit tests and condition values. */

static SdsInstructionRule neg_in_place_forms[] CCM1Q_DATA_AT(neg_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, 0, neg_bl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         word_alterable_data_operand_rules, 0, neg_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, 0, neg_ll_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         delegate_single_float_operand_rules, 0, eori_w0x8000_l_template),
};
static SdsInstructionRule negate_in_place_supplementary_forms[] CCM1Q_DATA_AT(negate_in_place_supplementary_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, eori_l_0x80000000_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         wide_float_push_source_rules, 0, eori_w0x8000_l_template),
};
static SdsInstructionRule *neg_in_place_rules_table[] CCM1Q_DATA_AT(neg_in_place_rules_table) = {
    &byte_negate_in_place_memory_or_data_register_rule,
    &word_negate_in_place_memory_or_data_register_rule,
    &long_negate_in_place_memory_or_data_register_rule,
    &single_float_negate_in_place_memory_rule,
    &rule_single_float_negate_in_place_form,
    &rule_wide_float_negate_in_place_form,
    0
};
static uint8_t neg_in_place_rules_table_alignment[4] CCM1Q_DATA_AT(neg_in_place_rules_table_alignment) = {0};
static SdsInstructionRule fpu_negate_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_negate_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 14, 0,
         floating_register_operand_rules, floating_register_operand_rules, fneg_x_l_template),
};
static SdsInstructionRule complement_in_place_forms[] CCM1Q_DATA_AT(complement_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, 0, not_bl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         word_alterable_data_operand_rules, 0, not_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, 0, not_ll_template),
};
static SdsInstructionRule *complement_in_place_rules_table[] CCM1Q_DATA_AT(complement_in_place_rules_table) = {
    &byte_complement_in_place_memory_or_data_register_rule,
    &word_complement_in_place_memory_or_data_register_rule,
    &long_complement_in_place_memory_or_data_register_rule,
    0
};
static SdsInstructionRule extend_in_place_forms[] CCM1Q_DATA_AT(extend_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_byte_integers_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         word_via_data_register_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         long_via_data_register_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, ext_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_byte_operand_rules, 0, and_w0xff_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_words_and_pointers_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_longs_and_pointers_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, ext_wlext_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_byte_operand_rules, 0, and_l0xff_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         signed_word_via_data_register_operand_rules, 0, ext_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, 0, and_l0xffff_l_template),
};
static SdsInstructionRule extend_in_place_supplementary_forms[] CCM1Q_DATA_AT(extend_in_place_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_longs_and_pointers_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         wide_float_push_source_rules, 0, compiler_empty_template_2),
};
static SdsInstructionRule *extend_in_place_rules_table[] CCM1Q_DATA_AT(extend_in_place_rules_table) = {
    &keep_byte_operand_rule,
    &truncate_word_data_register_to_byte_rule,
    &truncate_long_data_register_to_byte_rule,
    &sign_extend_byte_to_word_rule,
    &zero_extend_byte_to_word_in_place_rule,
    &keep_word_operand_rule,
    &truncate_long_register_to_word_rule,
    &sign_extend_byte_to_long_in_two_steps_rule,
    &zero_extend_byte_to_long_in_place_rule,
    &sign_extend_word_to_long_rule,
    &zero_extend_word_to_long_in_place_rule,
    &rule_long_extend_in_place_form,
    &rule_single_float_extend_in_place_form,
    &rule_wide_float_extend_in_place_form,
    0
};
static SdsInstructionRule *fpu_extend_in_place_float_rule_slot CCM1Q_DATA_AT(fpu_extend_in_place_float_rule_slot) = 0;
static uint8_t byte_extension_rule_supplementary_forms_padding[8] CCM1Q_DATA_AT(byte_extension_rule_supplementary_forms_padding) = {0};
static SdsInstructionRule byte_extension_rule_supplementary_forms[] CCM1Q_DATA_AT(byte_extension_rule_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, sign_extend_byte_to_long_extb_template),
};
static SdsInstructionRule fpu_extend_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_extend_rules_supplementary_forms) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         single_float_via_float_register_operand_rules, 0, compiler_empty_template_2),
};
static SdsInstructionRule fpu_extend_in_place_float_form[] CCM1Q_DATA_AT(fpu_extend_in_place_float_form) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         wide_float_via_float_register_operand_rules, 0, compiler_empty_template_2),
};
static SdsInstructionRule bit_field_test_forms[] CCM1Q_DATA_AT(bit_field_test_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_signed_byte_operand_rules, eight_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_unsigned_byte_operand_rules, eight_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_signed_byte_operand_rules, one_through_eight_constant_operand_rules, btst_lr1_lbeq_sgo_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_unsigned_byte_operand_rules, one_through_eight_constant_operand_rules, and_b1_r1_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         signed_word_via_data_register_operand_rules, sixteen_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, sixteen_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         signed_word_via_data_register_operand_rules, one_through_sixteen_constant_operand_rules, btst_lr1_lbeq_sgo_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, one_through_sixteen_constant_operand_rules, and_w1_r1_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         signed_long_via_data_register_operand_rules, thirty_two_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, thirty_two_constant_operand_rules, compiler_empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         signed_long_via_data_register_operand_rules, one_through_thirty_two_constant_operand_rules, btst_lr1_lbeq_sgo_1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         unsigned_long_or_pointer_via_data_register_operand_rules, one_through_thirty_two_constant_operand_rules, and_l1_r1_l_template),
};
static SdsInstructionRule *bit_field_test_rules_supplementary_table[] CCM1Q_DATA_AT(bit_field_test_rules_supplementary_table) = {
    &test_full_width_signed_byte_field_rule,
    &test_full_width_unsigned_byte_field_rule,
    &test_partial_signed_byte_field_rule,
    &test_partial_unsigned_byte_field_rule,
    &test_full_width_signed_word_field_rule,
    &test_full_width_unsigned_word_field_rule,
    &test_partial_signed_word_field_rule,
    &test_partial_unsigned_word_field_rule,
    &test_full_width_signed_long_field_rule,
    &test_full_width_unsigned_long_field_rule,
    &test_partial_signed_long_field_rule,
    &test_partial_unsigned_long_field_rule,
    0
};
static uint8_t bit_field_test_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(bit_field_test_rules_supplementary_table_padding) = {0};
static SdsInstructionRule call_no_arguments_supplementary_forms[] CCM1Q_DATA_AT(call_no_arguments_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_NO_ARGUMENTS, 0, TEMPORARY_INDEX,
         function_address_operand_rules, 0, x_l_y_template),
};
static SdsInstructionRule call_without_arguments_forms[] CCM1Q_DATA_AT(call_without_arguments_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_NO_ARGUMENTS, 0, 0,
         delegate_function_operand_rules, 0, jsr_l_template),
};
static SdsInstructionRule *call_without_arguments_rules_supplementary_table[] CCM1Q_DATA_AT(call_without_arguments_rules_supplementary_table) = {
    &rule_call_no_arguments_supplementary_forms,
    &rule_call_without_arguments_forms,
    0
};
static uint8_t call_without_arguments_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(call_without_arguments_rules_supplementary_table_padding) = {0};
static SdsInstructionRule call_with_result_address_supplementary_forms[] CCM1Q_DATA_AT(call_with_result_address_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_WITH_RESULT_ADDRESS, 0, TEMPORARY_INDEX,
         function_address_operand_rules, result_rule_override_operand_rules, x_l_y_template),
};
static SdsInstructionRule call_with_result_address_forms[] CCM1Q_DATA_AT(call_with_result_address_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_WITH_RESULT_ADDRESS, 0, 0,
         delegate_function_operand_rules, result_rule_override_operand_rules, jsr_l_template),
};
static SdsInstructionRule *call_with_result_address_rules_supplementary_table[] CCM1Q_DATA_AT(call_with_result_address_rules_supplementary_table) = {
    &rule_call_with_result_address_supplementary_forms,
    &rule_call_with_result_address_forms,
    0
};
static uint8_t call_with_result_address_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(call_with_result_address_rules_supplementary_table_padding) = {0};
static SdsInstructionRule push_argument_supplementary_forms[] CCM1Q_DATA_AT(push_argument_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_byte_integers_operand_rules, 0, push_byte_template),
};
static SdsInstructionRule push_forms[] CCM1Q_DATA_AT(push_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_words_and_pointers_operand_rules, 0, move_wla7_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         zero_constant_operand_rules, 0, clr_la7_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         long_indexed_or_symbolic_address_rules, 0, pea_l_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_longs_and_pointers_operand_rules, 0, move_lla7_template),
};
static SdsInstructionRule push_argument_or_negate_supplementary_forms[] CCM1Q_DATA_AT(push_argument_or_negate_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         single_float_immediate_constant_operand_rules, 0, push_single_float_immediate_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, forward_single_float_push_operand_template),
};
static SdsInstructionRule *negate_single_float_operand_rules_table[] CCM1Q_DATA_AT(negate_single_float_operand_rules_table) = {
    &rule_single_float_negate_form,
    0
};
static SdsInstructionRule push_argument_scalar_or_aggregate_forms[] CCM1Q_DATA_AT(push_argument_scalar_or_aggregate_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         negate_single_float_operand_rules, 0, move_lla7_eori_b0_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, move_lla7_1_template),
};
static SdsInstructionRule wide_float_immediate_push_and_negate_forms[] CCM1Q_DATA_AT(wide_float_immediate_push_and_negate_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         wide_float_immediate_constant_operand_rules, 0, push_wide_float_immediate_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE, 0, 0,
         wide_float_push_source_rules, 0, forward_negated_wide_float_operand_template),
};
static SdsInstructionRule *negate_wide_float_operand_rules_table[] CCM1Q_DATA_AT(negate_wide_float_operand_rules_table) = {
    &rule_wide_float_negate_form,
    0
};
static SdsInstructionRule push_negated_wide_float_form[] CCM1Q_DATA_AT(push_negated_wide_float_form) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         negate_wide_float_operand_rules, 0, move_llx4_a7_move_template),
};
static SdsInstructionRule float_and_block_push_forms[] CCM1Q_DATA_AT(float_and_block_push_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         wide_float_push_source_rules, 0, push_wide_float_from_memory_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, 0, push_one_byte_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_WORD, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, 0, push_byte_aligned_word_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_BYTES, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, 0, push_three_bytes_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_LONG, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, 0, push_byte_aligned_long_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_byte_aligned_block_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_BYTE_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_large_byte_aligned_block_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, 0, push_one_word_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, 0, move_lla7_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_WORDS, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, 0, push_three_words_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_TWO_LONGS, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, 0, push_two_longs_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_FIVE_WORDS, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules, 0, push_five_words_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_LONGS, EXPR_PUSH_ARGUMENT, 0, 0,
         aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules, 0, push_three_longs_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_word_aligned_block_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_WORD_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_large_word_aligned_block_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_long_aligned_block_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_LONG_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, TEMPORARY_INTEGER_PAIR,
         indirection_aggregate_or_member_pointer_operand_rules, 0, push_large_long_aligned_block_template),
};
static SdsInstructionRule *pea_push_rule_list_table[] CCM1Q_DATA_AT(pea_push_rule_list_table) = {
    &push_effective_address_rule,
    0
};
static SdsInstructionRule *push_rules_table[] CCM1Q_DATA_AT(push_rules_table) = {
    &rule_operand_push_argument_form,
    &push_word_operand_rule,
    &push_long_zero_rule,
    &push_effective_address_rule,
    &push_long_operand_rule,
    &push_single_float_immediate_rule,
    &push_negated_single_float_rule,
    &push_single_float_operand_rule,
    &push_wide_float_immediate_rule,
    &push_negated_wide_float_rule,
    &push_wide_float_from_memory_rule,
    &push_one_byte_rule,
    &push_byte_aligned_word_rule,
    &push_three_bytes_rule,
    &push_byte_aligned_long_rule,
    &push_byte_aligned_block_rule,
    &push_large_byte_aligned_block_rule,
    &push_one_word_rule,
    &push_one_long_rule,
    &push_three_words_rule,
    &push_two_longs_rule,
    &push_five_words_rule,
    &push_three_longs_rule,
    &push_word_aligned_block_rule,
    &push_large_word_aligned_block_rule,
    &push_long_aligned_block_rule,
    &push_large_long_aligned_block_rule,
    0
};
static SdsInstructionRule *fmove_d_push_rule_slot CCM1Q_DATA_AT(fmove_d_push_rule_slot) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_push_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_push_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         single_float_via_float_register_operand_rules, 0, push_single_float_register_template),
};
static SdsInstructionRule fmove_d_push_form[] CCM1Q_DATA_AT(fmove_d_push_form) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         wide_float_via_float_register_operand_rules, 0, push_wide_float_register_template),
};
static SdsInstructionRule integer_byte_condition_value_form[] CCM1Q_DATA_AT(integer_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, integer_condition_as_byte_template),
};
static SdsInstructionRule integer_word_condition_value_form[] CCM1Q_DATA_AT(integer_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_via_data_register_operand_rules, 0, integer_condition_as_word_template),
};
static SdsInstructionRule integer_long_condition_value_form[] CCM1Q_DATA_AT(integer_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_via_data_register_operand_rules, 0, integer_condition_as_long_template),
};
static SdsInstructionRule *integer_condition_values[M68K_CONDITION_VALUE_WIDTH_COUNT + 1] CCM1Q_DATA_AT(integer_condition_values) = {
    &rule_integer_byte_condition_value_form,
    &rule_integer_word_condition_value_form,
    &rule_integer_long_condition_value_form,
    0
};
static SdsInstructionRule extended_integer_condition_value_form[] CCM1Q_DATA_AT(extended_integer_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_via_data_register_operand_rules, 0, integer_condition_as_long_extb_template),
};
static SdsInstructionRule floating_byte_condition_value_form[] CCM1Q_DATA_AT(floating_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, fpu_condition_as_byte_template),
};
static SdsInstructionRule floating_word_condition_value_form[] CCM1Q_DATA_AT(floating_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_via_data_register_operand_rules, 0, fpu_condition_as_word_template),
};
static SdsInstructionRule floating_long_condition_value_form[] CCM1Q_DATA_AT(floating_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_via_data_register_operand_rules, 0, fpu_condition_as_long_template),
};
static SdsInstructionRule fbcc_byte_condition_value_form[] CCM1Q_DATA_AT(fbcc_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, fpu_condition_value_by_branch_template),
};
static SdsInstructionRule fbcc_word_condition_value_form[] CCM1Q_DATA_AT(fbcc_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_via_data_register_operand_rules, 0, fpu_condition_value_by_branch_template),
};
static SdsInstructionRule fbcc_long_condition_value_form[] CCM1Q_DATA_AT(fbcc_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_via_data_register_operand_rules, 0, fpu_condition_value_by_branch_template),
};
static SdsInstructionRule *floating_condition_values[M68K_CONDITION_VALUE_WIDTH_COUNT + 1] CCM1Q_DATA_AT(floating_condition_values) = {
    &rule_floating_byte_condition_value_form,
    &rule_floating_word_condition_value_form,
    &rule_floating_long_condition_value_form,
    0
};
static SdsInstructionRule extended_floating_condition_value_form[] CCM1Q_DATA_AT(extended_floating_condition_value_form) = {
    { M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_via_data_register_operand_rules, 0, fpu_condition_as_long_extb_template, '$' | ('l' << 8) },
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(byte_negate_in_place_memory_or_data_register_rule, neg_in_place_forms, 0)
CCM1Q_DATA_ALIAS(word_negate_in_place_memory_or_data_register_rule, neg_in_place_forms, 24)
CCM1Q_DATA_ALIAS(long_negate_in_place_memory_or_data_register_rule, neg_in_place_forms, 48)
CCM1Q_DATA_ALIAS(single_float_negate_in_place_memory_rule, neg_in_place_forms, 72)
CCM1Q_DATA_ALIAS(rule_single_float_negate_in_place_form, negate_in_place_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(rule_wide_float_negate_in_place_form, negate_in_place_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(neg_in_place_rules, neg_in_place_rules_table, 0)
CCM1Q_DATA_ALIAS(fneg_x_neg_in_place_rule_slot, neg_in_place_rules_table, 12)
CCM1Q_DATA_ALIAS(single_float_memory_negation_rule_slot, neg_in_place_rules_table, 16)
CCM1Q_DATA_ALIAS(fneg_x_neg_in_place_rule, fpu_negate_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(byte_complement_in_place_memory_or_data_register_rule, complement_in_place_forms, 0)
CCM1Q_DATA_ALIAS(word_complement_in_place_memory_or_data_register_rule, complement_in_place_forms, 24)
CCM1Q_DATA_ALIAS(long_complement_in_place_memory_or_data_register_rule, complement_in_place_forms, 48)
CCM1Q_DATA_ALIAS(complement_in_place_rules, complement_in_place_rules_table, 0)
CCM1Q_DATA_ALIAS(keep_byte_operand_rule, extend_in_place_forms, 0)
CCM1Q_DATA_ALIAS(truncate_word_data_register_to_byte_rule, extend_in_place_forms, 24)
CCM1Q_DATA_ALIAS(truncate_long_data_register_to_byte_rule, extend_in_place_forms, 48)
CCM1Q_DATA_ALIAS(sign_extend_byte_to_word_rule, extend_in_place_forms, 72)
CCM1Q_DATA_ALIAS(zero_extend_byte_to_word_in_place_rule, extend_in_place_forms, 96)
CCM1Q_DATA_ALIAS(keep_word_operand_rule, extend_in_place_forms, 120)
CCM1Q_DATA_ALIAS(truncate_long_register_to_word_rule, extend_in_place_forms, 144)
CCM1Q_DATA_ALIAS(sign_extend_byte_to_long_in_two_steps_rule, extend_in_place_forms, 168)
CCM1Q_DATA_ALIAS(zero_extend_byte_to_long_in_place_rule, extend_in_place_forms, 192)
CCM1Q_DATA_ALIAS(sign_extend_word_to_long_rule, extend_in_place_forms, 216)
CCM1Q_DATA_ALIAS(zero_extend_word_to_long_in_place_rule, extend_in_place_forms, 240)
CCM1Q_DATA_ALIAS(rule_long_extend_in_place_form, extend_in_place_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(rule_single_float_extend_in_place_form, extend_in_place_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(rule_wide_float_extend_in_place_form, extend_in_place_supplementary_forms, 48)
CCM1Q_DATA_ALIAS(extend_in_place_rules, extend_in_place_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_extension_rule_slot, extend_in_place_rules_table, 28)
CCM1Q_DATA_ALIAS(fpu_extend_in_place_double_rule_slot, extend_in_place_rules_table, 56)
CCM1Q_DATA_ALIAS(fpu_extend_in_place_float_rule_slot, fpu_extend_in_place_float_rule_slot, 0)
CCM1Q_DATA_ALIAS(byte_extension_rule_supplementary_forms, byte_extension_rule_supplementary_forms_padding, 8)
CCM1Q_DATA_ALIAS(fpu_extend_in_place_double_rule, fpu_extend_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fpu_extend_in_place_float_rule, fpu_extend_in_place_float_form, 0)
CCM1Q_DATA_ALIAS(test_full_width_signed_byte_field_rule, bit_field_test_forms, 0)
CCM1Q_DATA_ALIAS(test_full_width_unsigned_byte_field_rule, bit_field_test_forms, 24)
CCM1Q_DATA_ALIAS(test_partial_signed_byte_field_rule, bit_field_test_forms, 48)
CCM1Q_DATA_ALIAS(test_partial_unsigned_byte_field_rule, bit_field_test_forms, 72)
CCM1Q_DATA_ALIAS(test_full_width_signed_word_field_rule, bit_field_test_forms, 96)
CCM1Q_DATA_ALIAS(test_full_width_unsigned_word_field_rule, bit_field_test_forms, 120)
CCM1Q_DATA_ALIAS(test_partial_signed_word_field_rule, bit_field_test_forms, 144)
CCM1Q_DATA_ALIAS(test_partial_unsigned_word_field_rule, bit_field_test_forms, 168)
CCM1Q_DATA_ALIAS(test_full_width_signed_long_field_rule, bit_field_test_forms, 192)
CCM1Q_DATA_ALIAS(test_full_width_unsigned_long_field_rule, bit_field_test_forms, 216)
CCM1Q_DATA_ALIAS(test_partial_signed_long_field_rule, bit_field_test_forms, 240)
CCM1Q_DATA_ALIAS(test_partial_unsigned_long_field_rule, bit_field_test_forms, 264)
CCM1Q_DATA_ALIAS(bit_field_test_rules, bit_field_test_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_call_no_arguments_supplementary_forms, bit_field_test_rules_supplementary_table, 56)
CCM1Q_DATA_ALIAS(rule_call_without_arguments_forms, call_without_arguments_forms, 0)
CCM1Q_DATA_ALIAS(call_without_arguments_rules, call_without_arguments_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_call_with_result_address_supplementary_forms, call_without_arguments_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(rule_call_with_result_address_forms, call_with_result_address_forms, 0)
CCM1Q_DATA_ALIAS(call_with_result_address_rules, call_with_result_address_rules_supplementary_table, 0)
CCM1Q_DATA_ALIAS(rule_operand_push_argument_form, call_with_result_address_rules_supplementary_table, 16)
CCM1Q_DATA_ALIAS(push_word_operand_rule, push_forms, 0)
CCM1Q_DATA_ALIAS(push_long_zero_rule, push_forms, 24)
CCM1Q_DATA_ALIAS(push_effective_address_rule, push_forms, 48)
CCM1Q_DATA_ALIAS(push_long_operand_rule, push_forms, 72)
CCM1Q_DATA_ALIAS(push_single_float_immediate_rule, push_argument_or_negate_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(rule_single_float_negate_form, push_argument_or_negate_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(negate_single_float_operand_rules, negate_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(push_negated_single_float_rule, push_argument_scalar_or_aggregate_forms, 0)
CCM1Q_DATA_ALIAS(push_single_float_operand_rule, push_argument_scalar_or_aggregate_forms, 24)
CCM1Q_DATA_ALIAS(push_wide_float_immediate_rule, wide_float_immediate_push_and_negate_forms, 0)
CCM1Q_DATA_ALIAS(rule_wide_float_negate_form, wide_float_immediate_push_and_negate_forms, 24)
CCM1Q_DATA_ALIAS(negate_wide_float_operand_rules, negate_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(push_negated_wide_float_rule, push_negated_wide_float_form, 0)
CCM1Q_DATA_ALIAS(push_wide_float_from_memory_rule, float_and_block_push_forms, 0)
CCM1Q_DATA_ALIAS(push_one_byte_rule, float_and_block_push_forms, 24)
CCM1Q_DATA_ALIAS(push_byte_aligned_word_rule, float_and_block_push_forms, 48)
CCM1Q_DATA_ALIAS(push_three_bytes_rule, float_and_block_push_forms, 72)
CCM1Q_DATA_ALIAS(push_byte_aligned_long_rule, float_and_block_push_forms, 96)
CCM1Q_DATA_ALIAS(push_byte_aligned_block_rule, float_and_block_push_forms, 120)
CCM1Q_DATA_ALIAS(push_large_byte_aligned_block_rule, float_and_block_push_forms, 144)
CCM1Q_DATA_ALIAS(push_one_word_rule, float_and_block_push_forms, 168)
CCM1Q_DATA_ALIAS(push_one_long_rule, float_and_block_push_forms, 192)
CCM1Q_DATA_ALIAS(push_three_words_rule, float_and_block_push_forms, 216)
CCM1Q_DATA_ALIAS(push_two_longs_rule, float_and_block_push_forms, 240)
CCM1Q_DATA_ALIAS(push_five_words_rule, float_and_block_push_forms, 264)
CCM1Q_DATA_ALIAS(push_three_longs_rule, float_and_block_push_forms, 288)
CCM1Q_DATA_ALIAS(push_word_aligned_block_rule, float_and_block_push_forms, 312)
CCM1Q_DATA_ALIAS(push_large_word_aligned_block_rule, float_and_block_push_forms, 336)
CCM1Q_DATA_ALIAS(push_long_aligned_block_rule, float_and_block_push_forms, 360)
CCM1Q_DATA_ALIAS(push_large_long_aligned_block_rule, float_and_block_push_forms, 384)
CCM1Q_DATA_ALIAS(pea_push_rule_list, pea_push_rule_list_table, 0)
CCM1Q_DATA_ALIAS(push_rules, push_rules_table, 0)
CCM1Q_DATA_ALIAS(fmove_s_push_rule_slot, push_rules_table, 108)
CCM1Q_DATA_ALIAS(fmove_d_push_rule_slot, fmove_d_push_rule_slot, 0)
CCM1Q_DATA_ALIAS(fmove_s_push_rule, fpu_push_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(fmove_d_push_rule, fmove_d_push_form, 0)
CCM1Q_DATA_ALIAS(rule_integer_byte_condition_value_form, integer_byte_condition_value_form, 0)
CCM1Q_DATA_ALIAS(rule_integer_word_condition_value_form, integer_word_condition_value_form, 0)
CCM1Q_DATA_ALIAS(rule_integer_long_condition_value_form, integer_long_condition_value_form, 0)
CCM1Q_DATA_ALIAS(integer_condition_value_rules, integer_condition_values, 0)
CCM1Q_DATA_ALIAS(extended_integer_condition_value_rule, extended_integer_condition_value_form, 0)
CCM1Q_DATA_ALIAS(rule_floating_byte_condition_value_form, floating_byte_condition_value_form, 0)
CCM1Q_DATA_ALIAS(rule_floating_word_condition_value_form, floating_word_condition_value_form, 0)
CCM1Q_DATA_ALIAS(rule_floating_long_condition_value_form, floating_long_condition_value_form, 0)
CCM1Q_DATA_ALIAS(fbcc_byte_condition_value_rule, fbcc_byte_condition_value_form, 0)
CCM1Q_DATA_ALIAS(fbcc_word_condition_value_rule, fbcc_word_condition_value_form, 0)
CCM1Q_DATA_ALIAS(fbcc_long_condition_value_rule, fbcc_long_condition_value_form, 0)
CCM1Q_DATA_ALIAS(floating_condition_value_rules, floating_condition_values, 0)
CCM1Q_DATA_ALIAS(extended_floating_condition_value_rule, extended_floating_condition_value_form, 0)
CCM1Q_DATA_ALIAS(forward_single_float_push_operand_template, extended_floating_condition_value_form, 20)
