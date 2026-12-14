/* Integer and floating-point conversion rules. */

static SdsInstructionRule convert_signed_integers_forms[] CCM1Q_DATA_AT(convert_signed_integers_forms) = {
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_signed_integers_operand_rules_table[] CCM1Q_DATA_AT(convert_signed_integers_operand_rules_table) = {
    &match_single_float_to_signed_integer_conversion_rule,
    0
};
static SdsInstructionRule *convert_unsigned_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_unsigned_integers_and_pointers_operand_rules_table) = {
    &match_single_float_to_unsigned_integer_conversion_rule,
    0
};
static SdsInstructionRule *wide_float_to_signed_integer_operand_rules_table[] CCM1Q_DATA_AT(wide_float_to_signed_integer_operand_rules_table) = {
    &match_wide_float_to_signed_integer_conversion_rule,
    0
};
static SdsInstructionRule *wide_float_to_unsigned_integer_operand_rules_table[] CCM1Q_DATA_AT(wide_float_to_unsigned_integer_operand_rules_table) = {
    &match_wide_float_to_unsigned_integer_conversion_rule,
    0
};
static SdsInstructionRule float_to_integer_library_conversion_forms[] CCM1Q_DATA_AT(float_to_integer_library_conversion_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         delegate_signed_integers_operand_rules, convert_signed_integers_operand_rules, xnstosl_yj1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         delegate_unsigned_integers_and_pointers_operand_rules, convert_unsigned_integers_and_pointers_operand_rules, xnstoul_yj1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         delegate_signed_integers_operand_rules, wide_float_to_signed_integer_operand_rules, xndtosl_yj1_template),
};
static SdsInstructionRule integer_to_float_conversion_forms[] CCM1Q_DATA_AT(integer_to_float_conversion_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         delegate_unsigned_integers_and_pointers_operand_rules, wide_float_to_unsigned_integer_operand_rules, x_n_dtoul_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_byte_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_byte_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_word_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_word_or_pointer_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_long_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_byte_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_byte_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_word_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_word_or_pointer_via_d0_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_long_operand_rules, 0, compiler_empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules, 0, compiler_empty_template_2),
};
static SdsInstructionRule *signed_byte_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_to_single_float_operand_rules_table) = {
    &match_signed_byte_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_byte_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_byte_to_single_float_operand_rules_table) = {
    &match_unsigned_byte_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *signed_word_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(signed_word_to_single_float_operand_rules_table) = {
    &match_signed_word_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_word_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_to_single_float_operand_rules_table) = {
    &match_unsigned_word_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *signed_long_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(signed_long_to_single_float_operand_rules_table) = {
    &match_signed_long_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_long_to_single_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_long_to_single_float_operand_rules_table) = {
    &match_unsigned_long_to_single_float_conversion_rule,
    0
};
static SdsInstructionRule *signed_byte_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_to_wide_float_operand_rules_table) = {
    &match_signed_byte_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_byte_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_byte_to_wide_float_operand_rules_table) = {
    &match_unsigned_byte_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule *signed_word_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(signed_word_to_wide_float_operand_rules_table) = {
    &match_signed_word_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_word_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_to_wide_float_operand_rules_table) = {
    &match_unsigned_word_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule *signed_long_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(signed_long_to_wide_float_operand_rules_table) = {
    &match_signed_long_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_long_to_wide_float_operand_rules_table[] CCM1Q_DATA_AT(unsigned_long_to_wide_float_operand_rules_table) = {
    &match_unsigned_long_to_wide_float_conversion_rule,
    0
};
static SdsInstructionRule integer_to_single_float_library_forms[] CCM1Q_DATA_AT(integer_to_single_float_library_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_byte_to_single_float_operand_rules, ext_w_d0_ext_l_d0_x_z_n_sltos_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_byte_to_single_float_operand_rules, and_l_0xff_d0_x_z_n_ultos_y_j_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_word_to_single_float_operand_rules, ext_l_d0_x_z_n_sltos_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_word_to_single_float_operand_rules, and_l_0xffff_d0_x_z_n_ultos_y_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_long_to_single_float_operand_rules, x_z_n_sltos_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_long_to_single_float_operand_rules, x_z_n_ultos_y_j1_template),
};
static SdsInstructionRule integer_to_wide_float_library_forms[] CCM1Q_DATA_AT(integer_to_wide_float_library_forms) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_byte_to_wide_float_operand_rules, ext_w_d0_ext_l_d0_x_z_n_sltod_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_byte_to_wide_float_operand_rules, and_l_0xff_d0_x_z_n_ultod_y_j_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_word_to_wide_float_operand_rules, ext_l_d0_x_z_n_sltod_y_j1_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_word_to_wide_float_operand_rules, and_l_0xffff_d0_x_z_n_ultod_y_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_long_to_wide_float_operand_rules, x_z_n_sltod_y_j1_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, unsigned_long_to_wide_float_operand_rules, x_z_n_ultod_y_j1_template),
};
static SdsInstructionRule *convert_expression_rules_table[] CCM1Q_DATA_AT(convert_expression_rules_table) = {
    &load_zero_extended_byte_as_word_rule,
    &load_zero_extended_byte_as_long_rule,
    &load_zero_extended_word_as_long_rule,
    &load_zero_extended_word_as_long_rule,
    &load_zero_extended_word_as_long_rule,
    &convert_single_to_wide_float_in_software_rule,
    &convert_wide_to_single_float_in_software_rule,
    &convert_single_float_to_signed_integer_in_software_rule,
    &convert_single_float_to_unsigned_integer_in_software_rule,
    &convert_wide_float_to_signed_integer_in_software_rule,
    &convert_wide_float_to_unsigned_integer_in_software_rule,
    &convert_signed_byte_to_single_float_in_software_rule,
    &convert_unsigned_byte_to_single_float_in_software_rule,
    &convert_signed_word_to_single_float_in_software_rule,
    &convert_unsigned_word_to_single_float_in_software_rule,
    &convert_signed_long_to_single_float_in_software_rule,
    &convert_unsigned_long_to_single_float_in_software_rule,
    &convert_signed_byte_to_wide_float_in_software_rule,
    &convert_unsigned_byte_to_wide_float_in_software_rule,
    &convert_signed_word_to_wide_float_in_software_rule,
    &convert_unsigned_word_to_wide_float_in_software_rule,
    &convert_signed_long_to_wide_float_in_software_rule,
    &convert_unsigned_long_to_wide_float_in_software_rule,
    0
};
static SdsInstructionRule convert_signed_byte_to_single_float_using_extb_rule[] CCM1Q_DATA_AT(convert_signed_byte_to_single_float_using_extb_rule) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_byte_to_single_float_operand_rules, extb_l_d0_x_z_n_sltos_y_j1_template),
};
static SdsInstructionRule convert_signed_byte_to_wide_float_using_extb_rule[] CCM1Q_DATA_AT(convert_signed_byte_to_wide_float_using_extb_rule) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, TEMPORARY_THREE_COUNT_AND_INDEX,
         float_no_value_operand_size_rules, signed_byte_to_wide_float_operand_rules, extb_l_d0_x_z_n_sltod_y_j1_template),
};
static SdsInstructionRule match_signed_bit_field_conversion_form[] CCM1Q_DATA_AT(match_signed_bit_field_conversion_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_bit_field_via_bit_field_memory_or_pc_relative_operand_rules, 0, signed_bit_field_operand_template),
};
static SdsInstructionRule match_unsigned_bit_field_conversion_form[] CCM1Q_DATA_AT(match_unsigned_bit_field_conversion_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_bit_field_via_bit_field_memory_or_pc_relative_operand_rules, 0, unsigned_bit_field_operand_template),
};
static SdsInstructionRule *signed_bit_field_operand_rules_table[] CCM1Q_DATA_AT(signed_bit_field_operand_rules_table) = {
    &match_signed_bit_field_conversion_rule,
    0
};
static SdsInstructionRule *unsigned_bit_field_operand_rules_table[] CCM1Q_DATA_AT(unsigned_bit_field_operand_rules_table) = {
    &match_unsigned_bit_field_conversion_rule,
    0
};
static SdsInstructionRule bit_field_conversion_rules_supplementary_forms[] CCM1Q_DATA_AT(bit_field_conversion_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_register_integers_and_pointers_operand_rules, signed_bit_field_operand_rules, bfexts_r_l_template),
};
static SdsInstructionRule extract_unsigned_bit_field_to_register_rule[] CCM1Q_DATA_AT(extract_unsigned_bit_field_to_register_rule) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         compiler_register_integers_and_pointers_operand_rules, unsigned_bit_field_operand_rules, bfextu_r_l_template),
};
static SdsInstructionRule convert_wide_constant_bit_field_form CCM1Q_DATA_AT(convert_wide_constant_bit_field_form) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         single_float_source_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule convert_single_constant_bit_field_form CCM1Q_DATA_AT(convert_single_constant_bit_field_form) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         wide_float_source_operand_rules, 0, ref_left_operand_template);
static const void * wide_constant_conversion_operand_choices CCM1Q_DATA_AT(wide_constant_conversion_operand_choices) = match_single_to_wide_float_conversion_rule;
CCM1Q_ZERO_SPAN(4);
static const void * single_constant_conversion_operand_choices CCM1Q_DATA_AT(single_constant_conversion_operand_choices) = convert_single_constant_bit_field_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fmove_s_from_wide_rule CCM1Q_DATA_AT(fmove_s_from_wide_rule) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         wide_float_via_float_register_operand_rules, wide_constant_conversion_operand_choices_rules, fmove_s_r_l_4);
static SdsInstructionRule fmove_d_from_single_rule CCM1Q_DATA_AT(fmove_d_from_single_rule) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         single_float_via_float_register_operand_rules, single_constant_conversion_operand_choices_rules, fmove_d_r_l_2);
static SdsInstructionRule signed_operand_truncate_for_assignment CCM1Q_DATA_AT(signed_operand_truncate_for_assignment) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         floating_register_operand_rules, 0, ref_left_operand_template);
static const void * signed_truncation_assignment_operand_choices CCM1Q_DATA_AT(signed_truncation_assignment_operand_choices) = signed_operand_truncate_for_assignment_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_truncate_and_store_byte_form CCM1Q_DATA_AT(fpu_truncate_and_store_byte_form) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_SUPPLEMENTARY_REGISTER,
         signed_word_delegate_operand_choices_rules, signed_truncation_assignment_operand_choices_rules, fintrz_x_r_1_fmove_b_1_l);
static SdsInstructionRule fpu_truncate_and_store_word_form CCM1Q_DATA_AT(fpu_truncate_and_store_word_form) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_SUPPLEMENTARY_REGISTER,
         unsigned_word_delegate_operand_choices_rules, signed_truncation_assignment_operand_choices_rules, fintrz_x_r_1_fmove_w_1_l);
static SdsInstructionRule fpu_truncate_and_store_long_form CCM1Q_DATA_AT(fpu_truncate_and_store_long_form) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_SUPPLEMENTARY_REGISTER,
         signed_long_indirect_destination_rules, signed_truncation_assignment_operand_choices_rules, fintrz_x_r_1_fmove_l_1_l);
static SdsInstructionRule unsigned_operand_truncate_for_assignment CCM1Q_DATA_AT(unsigned_operand_truncate_for_assignment) =
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         floating_register_operand_rules, 0, ref_left_operand_template);
static const void * unsigned_truncation_assignment_operand_choices CCM1Q_DATA_AT(unsigned_truncation_assignment_operand_choices) = unsigned_operand_truncate_for_assignment_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule fpu_truncate_and_store_unsigned_long_form CCM1Q_DATA_AT(fpu_truncate_and_store_unsigned_long_form) =
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_SUPPLEMENTARY_REGISTER,
         delegate_unsigned_integers_and_pointers_operand_rules, unsigned_truncation_assignment_operand_choices_rules, fintrz_x_r_1_fsub_s_4f_1_fm);
static SdsInstructionRule fpu_truncate_and_store_unsigned_operand_form CCM1Q_DATA_AT(fpu_truncate_and_store_unsigned_operand_form) =
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_SUPPLEMENTARY_REGISTER,
         delegate_unsigned_integers_and_pointers_operand_rules, unsigned_truncation_assignment_operand_choices_rules, fintrz_x_r_1_fmove_l_1_l);
static SdsInstructionRule signed_operand_truncate_for_library_call CCM1Q_DATA_AT(signed_operand_truncate_for_library_call) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         link_address_operand_rules, 0, ref_left_operand_template);
static const void * signed_library_truncation_operand_choices CCM1Q_DATA_AT(signed_library_truncation_operand_choices) = signed_operand_truncate_for_library_call_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule unsigned_operand_truncate_for_library_call CCM1Q_DATA_AT(unsigned_operand_truncate_for_library_call) =
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         link_address_operand_rules, 0, ref_left_operand_template);
static const void * unsigned_library_truncation_operand_choices CCM1Q_DATA_AT(unsigned_library_truncation_operand_choices) = unsigned_operand_truncate_for_library_call_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule library_truncate_signed_float_form CCM1Q_DATA_AT(library_truncate_signed_float_form) =
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_signed_integers_operand_rules, signed_library_truncation_operand_choices_rules, x_fintrz_y);
static SdsInstructionRule library_truncate_unsigned_float_form CCM1Q_DATA_AT(library_truncate_unsigned_float_form) =
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_unsigned_integers_and_pointers_operand_rules, unsigned_library_truncation_operand_choices_rules, x_fuintrz_y);
static SdsInstructionRule signed_byte_to_fpu_operand_form CCM1Q_DATA_AT(signed_byte_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_byte_via_byte_logical_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule signed_word_to_fpu_operand_form CCM1Q_DATA_AT(signed_word_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_word_via_word_data_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule signed_long_to_fpu_operand_form CCM1Q_DATA_AT(signed_long_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         signed_long_via_long_data_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule unsigned_byte_to_fpu_operand_form CCM1Q_DATA_AT(unsigned_byte_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_byte_via_byte_logical_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule unsigned_word_to_fpu_operand_form CCM1Q_DATA_AT(unsigned_word_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_word_or_pointer_via_word_data_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule unsigned_long_to_fpu_operand_form CCM1Q_DATA_AT(unsigned_long_to_fpu_operand_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         unsigned_long_or_pointer_via_long_data_operand_rules, 0, ref_left_operand_template);
static const void * fpu_signed_byte_operand_choices CCM1Q_DATA_AT(fpu_signed_byte_operand_choices) = signed_byte_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * fpu_signed_word_operand_choices CCM1Q_DATA_AT(fpu_signed_word_operand_choices) = signed_word_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * fpu_signed_long_operand_choices CCM1Q_DATA_AT(fpu_signed_long_operand_choices) = signed_long_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * fpu_unsigned_byte_operand_choices CCM1Q_DATA_AT(fpu_unsigned_byte_operand_choices) = unsigned_byte_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * fpu_unsigned_word_operand_choices CCM1Q_DATA_AT(fpu_unsigned_word_operand_choices) = unsigned_word_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * fpu_unsigned_long_operand_choices CCM1Q_DATA_AT(fpu_unsigned_long_operand_choices) = unsigned_long_to_fpu_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule signed_byte_fmove_assignment_form CCM1Q_DATA_AT(signed_byte_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, fpu_signed_byte_operand_choices_rules, fmove_b_r_l);
static SdsInstructionRule signed_word_fmove_assignment_form CCM1Q_DATA_AT(signed_word_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, fpu_signed_word_operand_choices_rules, fmove_w_r_l);
static SdsInstructionRule signed_long_fmove_assignment_form CCM1Q_DATA_AT(signed_long_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         floating_register_operand_rules, fpu_signed_long_operand_choices_rules, fmove_l_r_l);
static SdsInstructionRule unsigned_byte_fmove_assignment_form CCM1Q_DATA_AT(unsigned_byte_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_INTEGER,
         floating_register_operand_rules, fpu_unsigned_byte_operand_choices_rules, moveq_l_0_1_move_b_r_1_fmove);
static SdsInstructionRule unsigned_word_fmove_assignment_form CCM1Q_DATA_AT(unsigned_word_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_INTEGER,
         floating_register_operand_rules, fpu_unsigned_word_operand_choices_rules, moveq_l_0_1_move_w_r_1_fmove);
static SdsInstructionRule unsigned_long_fmove_assignment_form CCM1Q_DATA_AT(unsigned_long_fmove_assignment_form) =
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, TEMPORARY_INTEGER,
         floating_register_operand_rules, fpu_unsigned_long_operand_choices_rules, move_l_r_1_bchg_l_31_1_fmove);
static SdsInstructionRule *fpu_conversion_rules_storage[] CCM1Q_DATA_AT(fpu_conversion_rules) = {
    (SdsInstructionRule *)fmove_s_from_wide_rule_data,
    (SdsInstructionRule *)fmove_d_from_single_rule_data,
    (SdsInstructionRule *)fpu_truncate_and_store_byte_form_data,
    (SdsInstructionRule *)fpu_truncate_and_store_word_form_data,
    (SdsInstructionRule *)fpu_truncate_and_store_long_form_data,
    (SdsInstructionRule *)fpu_truncate_and_store_unsigned_long_form_data,
    (SdsInstructionRule *)fpu_truncate_and_store_unsigned_operand_form_data,
    (SdsInstructionRule *)signed_byte_fmove_assignment_form_data,
    (SdsInstructionRule *)signed_word_fmove_assignment_form_data,
    (SdsInstructionRule *)signed_long_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_byte_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_word_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_long_fmove_assignment_form_data,
    0,
};
static SdsInstructionRule *fpu_library_fintrz_conversion_rules_storage[] CCM1Q_DATA_AT(fpu_library_fintrz_conversion_rules) = {
    (SdsInstructionRule *)fmove_s_from_wide_rule_data,
    (SdsInstructionRule *)fmove_d_from_single_rule_data,
    (SdsInstructionRule *)library_truncate_signed_float_form_data,
    (SdsInstructionRule *)library_truncate_unsigned_float_form_data,
    (SdsInstructionRule *)signed_byte_fmove_assignment_form_data,
    (SdsInstructionRule *)signed_word_fmove_assignment_form_data,
    (SdsInstructionRule *)signed_long_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_byte_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_word_fmove_assignment_form_data,
    (SdsInstructionRule *)unsigned_long_fmove_assignment_form_data,
    0,
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(match_single_float_to_signed_integer_conversion_rule, convert_signed_integers_forms, 0)
CCM1Q_DATA_ALIAS(match_single_float_to_unsigned_integer_conversion_rule, convert_signed_integers_forms, 24)
CCM1Q_DATA_ALIAS(match_wide_float_to_signed_integer_conversion_rule, convert_signed_integers_forms, 48)
CCM1Q_DATA_ALIAS(match_wide_float_to_unsigned_integer_conversion_rule, convert_signed_integers_forms, 72)
CCM1Q_DATA_ALIAS(convert_signed_integers_operand_rules, convert_signed_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(convert_unsigned_integers_and_pointers_operand_rules, convert_unsigned_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_float_to_signed_integer_operand_rules, wide_float_to_signed_integer_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_float_to_unsigned_integer_operand_rules, wide_float_to_unsigned_integer_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(convert_single_float_to_signed_integer_in_software_rule, float_to_integer_library_conversion_forms, 0)
CCM1Q_DATA_ALIAS(convert_single_float_to_unsigned_integer_in_software_rule, float_to_integer_library_conversion_forms, 24)
CCM1Q_DATA_ALIAS(convert_wide_float_to_signed_integer_in_software_rule, float_to_integer_library_conversion_forms, 48)
CCM1Q_DATA_ALIAS(convert_wide_float_to_unsigned_integer_in_software_rule, integer_to_float_conversion_forms, 0)
CCM1Q_DATA_ALIAS(match_signed_byte_to_single_float_conversion_rule, integer_to_float_conversion_forms, 24)
CCM1Q_DATA_ALIAS(match_unsigned_byte_to_single_float_conversion_rule, integer_to_float_conversion_forms, 48)
CCM1Q_DATA_ALIAS(match_signed_word_to_single_float_conversion_rule, integer_to_float_conversion_forms, 72)
CCM1Q_DATA_ALIAS(match_unsigned_word_to_single_float_conversion_rule, integer_to_float_conversion_forms, 96)
CCM1Q_DATA_ALIAS(match_signed_long_to_single_float_conversion_rule, integer_to_float_conversion_forms, 120)
CCM1Q_DATA_ALIAS(match_unsigned_long_to_single_float_conversion_rule, integer_to_float_conversion_forms, 144)
CCM1Q_DATA_ALIAS(match_signed_byte_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 168)
CCM1Q_DATA_ALIAS(match_unsigned_byte_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 192)
CCM1Q_DATA_ALIAS(match_signed_word_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 216)
CCM1Q_DATA_ALIAS(match_unsigned_word_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 240)
CCM1Q_DATA_ALIAS(match_signed_long_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 264)
CCM1Q_DATA_ALIAS(match_unsigned_long_to_wide_float_conversion_rule, integer_to_float_conversion_forms, 288)
CCM1Q_DATA_ALIAS(signed_byte_to_single_float_operand_rules, signed_byte_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_to_single_float_operand_rules, unsigned_byte_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_to_single_float_operand_rules, signed_word_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_to_single_float_operand_rules, unsigned_word_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_to_single_float_operand_rules, signed_long_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_to_single_float_operand_rules, unsigned_long_to_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_to_wide_float_operand_rules, signed_byte_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_to_wide_float_operand_rules, unsigned_byte_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_to_wide_float_operand_rules, signed_word_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_to_wide_float_operand_rules, unsigned_word_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_to_wide_float_operand_rules, signed_long_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_to_wide_float_operand_rules, unsigned_long_to_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(convert_signed_byte_to_single_float_in_software_rule, integer_to_single_float_library_forms, 0)
CCM1Q_DATA_ALIAS(convert_unsigned_byte_to_single_float_in_software_rule, integer_to_single_float_library_forms, 24)
CCM1Q_DATA_ALIAS(convert_signed_word_to_single_float_in_software_rule, integer_to_single_float_library_forms, 48)
CCM1Q_DATA_ALIAS(convert_unsigned_word_to_single_float_in_software_rule, integer_to_single_float_library_forms, 72)
CCM1Q_DATA_ALIAS(convert_signed_long_to_single_float_in_software_rule, integer_to_single_float_library_forms, 96)
CCM1Q_DATA_ALIAS(convert_unsigned_long_to_single_float_in_software_rule, integer_to_single_float_library_forms, 120)
CCM1Q_DATA_ALIAS(convert_signed_byte_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 0)
CCM1Q_DATA_ALIAS(convert_unsigned_byte_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 24)
CCM1Q_DATA_ALIAS(convert_signed_word_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 48)
CCM1Q_DATA_ALIAS(convert_unsigned_word_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 72)
CCM1Q_DATA_ALIAS(convert_signed_long_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 96)
CCM1Q_DATA_ALIAS(convert_unsigned_long_to_wide_float_in_software_rule, integer_to_wide_float_library_forms, 120)
CCM1Q_DATA_ALIAS(convert_expression_rules, convert_expression_rules_table, 0)
CCM1Q_DATA_ALIAS(bit_field_conversion_first_choice_slot, convert_expression_rules_table, 12)
CCM1Q_DATA_ALIAS(bit_field_conversion_second_choice_slot, convert_expression_rules_table, 16)
CCM1Q_DATA_ALIAS(conversion_rules, convert_expression_rules_table, 20)
CCM1Q_DATA_ALIAS(signed_byte_to_single_float_rule_slot, convert_expression_rules_table, 44)
CCM1Q_DATA_ALIAS(signed_byte_to_wide_float_rule_slot, convert_expression_rules_table, 68)
CCM1Q_DATA_ALIAS(convert_signed_byte_to_single_float_using_extb_rule, convert_signed_byte_to_single_float_using_extb_rule, 0)
CCM1Q_DATA_ALIAS(convert_signed_byte_to_wide_float_using_extb_rule, convert_signed_byte_to_wide_float_using_extb_rule, 0)
CCM1Q_DATA_ALIAS(match_signed_bit_field_conversion_rule, match_signed_bit_field_conversion_form, 0)
CCM1Q_DATA_ALIAS(match_unsigned_bit_field_conversion_rule, match_unsigned_bit_field_conversion_form, 0)
CCM1Q_DATA_ALIAS(signed_bit_field_operand_rules, signed_bit_field_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_bit_field_operand_rules, unsigned_bit_field_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(bit_field_conversion_rules_supplementary_forms, bit_field_conversion_rules_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(extract_unsigned_bit_field_to_register_rule, extract_unsigned_bit_field_to_register_rule, 0)
CCM1Q_DATA_ALIAS(match_single_to_wide_float_conversion_rule, convert_wide_constant_bit_field_form, 0)
CCM1Q_DATA_ALIAS(convert_single_constant_bit_field_form_data, convert_single_constant_bit_field_form, 0)
CCM1Q_DATA_ALIAS(wide_constant_conversion_operand_choices_rules, wide_constant_conversion_operand_choices, 0)
CCM1Q_DATA_ALIAS(single_constant_conversion_operand_choices_rules, single_constant_conversion_operand_choices, 0)
CCM1Q_DATA_ALIAS(fmove_s_from_wide_rule_data, fmove_s_from_wide_rule, 0)
CCM1Q_DATA_ALIAS(fmove_d_from_single_rule_data, fmove_d_from_single_rule, 0)
CCM1Q_DATA_ALIAS(signed_operand_truncate_for_assignment_data, signed_operand_truncate_for_assignment, 0)
CCM1Q_DATA_ALIAS(signed_truncation_assignment_operand_choices_rules, signed_truncation_assignment_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_truncate_and_store_byte_form_data, fpu_truncate_and_store_byte_form, 0)
CCM1Q_DATA_ALIAS(fpu_truncate_and_store_word_form_data, fpu_truncate_and_store_word_form, 0)
CCM1Q_DATA_ALIAS(fpu_truncate_and_store_long_form_data, fpu_truncate_and_store_long_form, 0)
CCM1Q_DATA_ALIAS(unsigned_operand_truncate_for_assignment_data, unsigned_operand_truncate_for_assignment, 0)
CCM1Q_DATA_ALIAS(unsigned_truncation_assignment_operand_choices_rules, unsigned_truncation_assignment_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_truncate_and_store_unsigned_long_form_data, fpu_truncate_and_store_unsigned_long_form, 0)
CCM1Q_DATA_ALIAS(fpu_truncate_and_store_unsigned_operand_form_data, fpu_truncate_and_store_unsigned_operand_form, 0)
CCM1Q_DATA_ALIAS(signed_operand_truncate_for_library_call_data, signed_operand_truncate_for_library_call, 0)
CCM1Q_DATA_ALIAS(signed_library_truncation_operand_choices_rules, signed_library_truncation_operand_choices, 0)
CCM1Q_DATA_ALIAS(unsigned_operand_truncate_for_library_call_data, unsigned_operand_truncate_for_library_call, 0)
CCM1Q_DATA_ALIAS(unsigned_library_truncation_operand_choices_rules, unsigned_library_truncation_operand_choices, 0)
CCM1Q_DATA_ALIAS(library_truncate_signed_float_form_data, library_truncate_signed_float_form, 0)
CCM1Q_DATA_ALIAS(library_truncate_unsigned_float_form_data, library_truncate_unsigned_float_form, 0)
CCM1Q_DATA_ALIAS(signed_byte_to_fpu_operand_form_data, signed_byte_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(signed_word_to_fpu_operand_form_data, signed_word_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(signed_long_to_fpu_operand_form_data, signed_long_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_to_fpu_operand_form_data, unsigned_byte_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(unsigned_word_to_fpu_operand_form_data, unsigned_word_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(unsigned_long_to_fpu_operand_form_data, unsigned_long_to_fpu_operand_form, 0)
CCM1Q_DATA_ALIAS(fpu_signed_byte_operand_choices_rules, fpu_signed_byte_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_signed_word_operand_choices_rules, fpu_signed_word_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_signed_long_operand_choices_rules, fpu_signed_long_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_unsigned_byte_operand_choices_rules, fpu_unsigned_byte_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_unsigned_word_operand_choices_rules, fpu_unsigned_word_operand_choices, 0)
CCM1Q_DATA_ALIAS(fpu_unsigned_long_operand_choices_rules, fpu_unsigned_long_operand_choices, 0)
CCM1Q_DATA_ALIAS(signed_byte_fmove_assignment_form_data, signed_byte_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(signed_word_fmove_assignment_form_data, signed_word_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(signed_long_fmove_assignment_form_data, signed_long_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_fmove_assignment_form_data, unsigned_byte_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(unsigned_word_fmove_assignment_form_data, unsigned_word_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(unsigned_long_fmove_assignment_form_data, unsigned_long_fmove_assignment_form, 0)
CCM1Q_DATA_ALIAS(fpu_conversion_rules, fpu_conversion_rules, 0)
CCM1Q_DATA_ALIAS(fpu_library_fintrz_conversion_rules, fpu_library_fintrz_conversion_rules, 0)
