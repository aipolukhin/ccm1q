/* Register, immediate, and constant operand forms. */

static uint8_t empty_operand_template_storage[4] CCM1Q_DATA_AT(empty_operand_template_storage) = {0};
static char left_operand_template[3] CCM1Q_DATA_AT(left_operand_template) = "$l";
static char operand_placeholder_templates[9] CCM1Q_DATA_AT(operand_placeholder_templates) = "\000" "$r\000\000$0";
static char a0_s[5] CCM1Q_DATA_AT(a0_s) = "$0:s";
CCM1Q_ZERO_SPAN(3);
static char text_l_z[8] CCM1Q_DATA_AT(text_l_z) = "($l:z)+";
static char text_l_z_2[8] CCM1Q_DATA_AT(text_l_z_2) = "-($l:z)";
#define REGISTER_RULE(classes, reg) \
    RULE(classes, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, reg, TEMPORARY_NONE, 0, 0, 0)

static SdsInstructionRule register_allocation_forms[] CCM1Q_DATA_AT(register_allocation_forms) = {
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D0),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D1),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D2),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D3),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D4),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D5),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D6),
    REGISTER_RULE(M68K_CLASSES_INTEGER_REGISTERS, M68K_REGISTER_D7),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A0),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A1),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A2),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A3),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A4),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A5),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A6),
    REGISTER_RULE(M68K_CLASSES_POINTERS, M68K_REGISTER_A7),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP0),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP1),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP2),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP3),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP4),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP5),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP6),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP7),
};
static SdsInstructionRule register_operand_forms[] CCM1Q_DATA_AT(register_operand_forms) = {
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D0),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D1),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D2),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D3),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D4),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D5),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D6),
    REGISTER_RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, M68K_REGISTER_D7),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A0),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A1),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A2),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A3),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A4),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A5),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A6),
    REGISTER_RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, M68K_REGISTER_A7),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP0),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP1),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP2),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP3),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP4),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP5),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP6),
    REGISTER_RULE(M68K_CLASSES_FLOATS, M68K_REGISTER_FP7),
};

#undef REGISTER_RULE
static SdsInstructionRule *d0_operand_rules_table[] CCM1Q_DATA_AT(d0_operand_rules_table) = {
    &d0_operand_rule,
    0
};
static SdsInstructionRule *d1_operand_rules_table[] CCM1Q_DATA_AT(d1_operand_rules_table) = {
    &d1_operand_rule,
    0
};
static SdsInstructionRule *register_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_table) = {
    &d0_operand_rule,
    &d1_operand_rule,
    &d2_operand_rule,
    &d3_operand_rule,
    &d4_operand_rule,
    &d5_operand_rule,
    &d6_operand_rule,
    &d7_operand_rule,
    0
};
static uint8_t register_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *register_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(register_word_or_long_integers_and_pointers_operand_rules_table) = {
    &a0_operand_rule,
    &a1_operand_rule,
    &a2_operand_rule,
    &a3_operand_rule,
    &a4_operand_rule,
    &a5_operand_rule,
    &a6_operand_rule,
    &a7_operand_rule,
    0
};
static uint8_t register_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(register_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static const void * alternate_register_operand_choices CCM1Q_DATA_AT(alternate_register_operand_choices) = &fp0_operand_rule;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *register_operand_supplementary_table[] CCM1Q_DATA_AT(register_operand_supplementary_table) = {
    &fp0_operand_rule,
    &fp1_operand_rule,
    &fp2_operand_rule,
    &fp3_operand_rule,
    &fp4_operand_rule,
    &fp5_operand_rule,
    &fp6_operand_rule,
    &fp7_operand_rule,
    0
};
static uint8_t register_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(register_operand_supplementary_table_padding) = {0};
static SdsInstructionRule delegate_byte_integers_forms[] CCM1Q_DATA_AT(delegate_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(delegate_byte_integers_operand_rules_table) = {
    &byte_via_data_register_rule,
    0
};
static SdsInstructionRule *delegate_signed_byte_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_byte_operand_rules_table) = {
    &signed_byte_via_data_register_rule,
    0
};
static SdsInstructionRule *delegate_unsigned_byte_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_byte_operand_rules_table) = {
    &unsigned_byte_via_data_register_rule,
    0
};
static SdsInstructionRule delegate_words_and_pointers_forms[] CCM1Q_DATA_AT(delegate_words_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *word_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(word_via_data_register_operand_rules_table) = {
    &word_via_data_register_rule,
    0
};
static SdsInstructionRule *signed_word_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(signed_word_via_data_register_operand_rules_table) = {
    &signed_word_via_data_register_rule,
    0
};
static SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_words_and_pointers_operand_rules_table) = {
    &unsigned_word_or_pointer_via_data_register_rule,
    0
};
static SdsInstructionRule delegate_longs_and_pointers_forms[] CCM1Q_DATA_AT(delegate_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *long_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(long_via_data_register_operand_rules_table) = {
    &long_via_data_register_rule,
    0
};
static SdsInstructionRule *signed_long_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(signed_long_via_data_register_operand_rules_table) = {
    &signed_long_via_data_register_rule,
    0
};
static SdsInstructionRule *unsigned_long_or_pointer_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(unsigned_long_or_pointer_via_data_register_operand_rules_table) = {
    &unsigned_long_or_pointer_via_data_register_rule,
    0
};
static SdsInstructionRule integer_register_delegate_form CCM1Q_DATA_AT(integer_register_delegate_form) =
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule delegate_signed_integers_forms[] CCM1Q_DATA_AT(delegate_signed_integers_forms) = {
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d0_operand_rules, 0, ref_left_operand_template),
};
static const void * integer_register_delegate_choices CCM1Q_DATA_AT(integer_register_delegate_choices) = integer_register_delegate_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *delegate_signed_integers_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_integers_operand_rules_table) = {
    &signed_integer_via_d0_rule,
    0
};
static SdsInstructionRule *delegate_unsigned_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_integers_and_pointers_operand_rules_table) = {
    &unsigned_integer_or_pointer_via_d0_rule,
    0
};
static SdsInstructionRule *long_via_d0_operand_rules_table[] CCM1Q_DATA_AT(long_via_d0_operand_rules_table) = {
    &long_via_d0_rule,
    0
};
static SdsInstructionRule *operand_delegate_rules[] CCM1Q_DATA_AT(operand_delegate_rules) = {
    &signed_byte_via_d0_rule,
    0
};
static SdsInstructionRule *unsigned_byte_via_d0_operand_rules_table[] CCM1Q_DATA_AT(unsigned_byte_via_d0_operand_rules_table) = {
    &unsigned_byte_via_d0_rule,
    0
};
static SdsInstructionRule *signed_word_via_d0_operand_rules_table[] CCM1Q_DATA_AT(signed_word_via_d0_operand_rules_table) = {
    &signed_word_via_d0_rule,
    0
};
static SdsInstructionRule *unsigned_word_or_pointer_via_d0_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_or_pointer_via_d0_operand_rules_table) = {
    &unsigned_word_or_pointer_via_d0_rule,
    0
};
static SdsInstructionRule *delegate_signed_long_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_long_operand_rules_table) = {
    &signed_long_via_d0_rule,
    0
};
static SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_longs_and_pointers_operand_rules_table) = {
    &unsigned_long_or_pointer_via_d0_rule,
    0
};
static SdsInstructionRule d1_long_type_filters[] CCM1Q_DATA_AT(d1_long_type_filters) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d1_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d1_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         d1_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *long_via_d1_operand_rules_table[] CCM1Q_DATA_AT(long_via_d1_operand_rules_table) = {
    &long_via_d1_rule,
    0
};
static SdsInstructionRule *signed_long_via_d1_operand_rules_table[] CCM1Q_DATA_AT(signed_long_via_d1_operand_rules_table) = {
    &signed_long_via_d1_rule,
    0
};
static SdsInstructionRule *unsigned_long_or_pointer_via_d1_operand_rules_table[] CCM1Q_DATA_AT(unsigned_long_or_pointer_via_d1_operand_rules_table) = {
    &unsigned_long_or_pointer_via_d1_rule,
    0
};
static SdsInstructionRule word_address_register_delegate_forms[] CCM1Q_DATA_AT(word_address_register_delegate_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_table) = {
    &word_via_address_register_rule,
    0
};
static SdsInstructionRule long_address_register_delegate_form[] CCM1Q_DATA_AT(long_address_register_delegate_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *long_via_address_register_operand_rules_table[] CCM1Q_DATA_AT(long_via_address_register_operand_rules_table) = {
    &long_via_address_register_rule,
    0
};
static SdsInstructionRule *operand_register_rules[] CCM1Q_DATA_AT(operand_register_rules) = {
    &a0_operand_rule,
    &a1_operand_rule,
    0
};
static uint8_t operand_register_rules_alignment[4] CCM1Q_DATA_AT(operand_register_rules_alignment) = {0};
static SdsInstructionRule *a6_operand_rules_table[] CCM1Q_DATA_AT(a6_operand_rules_table) = {
    &a6_operand_rule,
    0
};
static SdsInstructionRule *byte_via_data_register_operand_rules_table[] CCM1Q_DATA_AT(byte_via_data_register_operand_rules_table) = {
    &byte_via_data_register_rule,
    0
};
static SdsInstructionRule *delegate_signed_word_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_table) = {
    &signed_word_via_data_register_rule,
    &signed_word_via_address_register_rule,
    0
};
static uint8_t delegate_signed_word_operand_rules_table_alignment[4] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_table_alignment) = {0};
static SdsInstructionRule *word_data_or_address_register_operand_rules_table[] CCM1Q_DATA_AT(word_data_or_address_register_operand_rules_table) = {
    &word_via_data_register_rule,
    &word_via_address_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *delegate_operand_supplementary_table[] CCM1Q_DATA_AT(delegate_operand_supplementary_table) = {
    &long_via_data_register_rule,
    &long_via_address_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule floating_register_delegate_forms[] CCM1Q_DATA_AT(floating_register_delegate_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         floating_register_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         floating_register_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *single_float_via_float_register_operand_rules_table[] CCM1Q_DATA_AT(single_float_via_float_register_operand_rules_table) = {
    &single_float_via_float_register_rule,
    0
};
static SdsInstructionRule *wide_float_via_float_register_operand_rules_table[] CCM1Q_DATA_AT(wide_float_via_float_register_operand_rules_table) = {
    &wide_float_via_float_register_rule,
    0
};
static SdsInstructionRule *result_rule_override_operand_rules_table[] CCM1Q_DATA_AT(result_rule_override_operand_rules_table) = {
    &a1_operand_rule,
    0
};
static SdsInstructionRule convert_or_delegate_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_word_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_signed_word_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_or_delegate_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_operand_rules_table) = {
    &use_signed_word_register_as_long_rule,
    &signed_word_index_for_long_address_rule,
    0
};
static uint8_t convert_or_delegate_longs_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule empty_long_operand_form CCM1Q_DATA_AT(empty_long_operand_form) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 0, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule empty_long_register_operand_form CCM1Q_DATA_AT(empty_long_register_operand_form) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 1, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule empty_single_float_operand_form CCM1Q_DATA_AT(empty_single_float_operand_form) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 0, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule empty_single_float_alternate_operand_form CCM1Q_DATA_AT(empty_single_float_alternate_operand_form) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 1, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule empty_wide_float_operand_form CCM1Q_DATA_AT(empty_wide_float_operand_form) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 0, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule empty_wide_float_alternate_operand_form CCM1Q_DATA_AT(empty_wide_float_alternate_operand_form) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 1, 0,
         0, 0, compiler_empty_template_2);
static SdsInstructionRule no_value_word_or_long_integers_and_pointers_forms[] CCM1Q_DATA_AT(no_value_word_or_long_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 0, 0,
         0, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 1, 0,
         0, 0, compiler_empty_template_2),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 2, 0,
         0, 0, compiler_empty_template_2),
};
static const void * empty_long_alternate_operand_choices CCM1Q_DATA_AT(empty_long_alternate_operand_choices) = empty_long_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * empty_long_register_operand_choices CCM1Q_DATA_AT(empty_long_register_operand_choices) = empty_long_register_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * empty_single_float_operand_choices CCM1Q_DATA_AT(empty_single_float_operand_choices) = empty_single_float_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * empty_single_float_alternate_operand_choices CCM1Q_DATA_AT(empty_single_float_alternate_operand_choices) = empty_single_float_alternate_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * empty_wide_float_operand_choices CCM1Q_DATA_AT(empty_wide_float_operand_choices) = empty_wide_float_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * empty_wide_float_alternate_operand_choices CCM1Q_DATA_AT(empty_wide_float_alternate_operand_choices) = empty_wide_float_alternate_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_no_value_rules[] CCM1Q_DATA_AT(operand_no_value_rules) = {
    &integer_no_value_rule,
    0
};
static SdsInstructionRule *integer_no_value_preferred_rules_table[] CCM1Q_DATA_AT(integer_no_value_preferred_rules_table) = {
    &integer_no_value_preferred_rule,
    0
};
static SdsInstructionRule *integer_no_value_high_priority_rules_table[] CCM1Q_DATA_AT(integer_no_value_high_priority_rules_table) = {
    &integer_no_value_high_priority_rule,
    0
};
static SdsInstructionRule constant_integers_and_pointers_forms[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ZERO, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule byte_constant_operand_form CCM1Q_DATA_AT(byte_constant_operand_form) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_NONZERO, 0,
         0, 0, empty_template_3);
static SdsInstructionRule one_and_two_constant_forms[] CCM1Q_DATA_AT(one_and_two_constant_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_TWO, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms[] CCM1Q_DATA_AT(constant_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_THREE, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule power_of_two_and_negative_constant_forms[] CCM1Q_DATA_AT(power_of_two_and_negative_constant_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FOUR, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_EIGHT, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIXTEEN, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_THIRTY_TWO, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ADJUSTED_MINUS_ONE, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ADJUSTED_MINUS_TWO, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ADJUSTED_MINUS_FOUR, 0,
         0, 0, a0_s_template),
};
static SdsInstructionRule adjusted_minus_eight_constant_form[] CCM1Q_DATA_AT(adjusted_minus_eight_constant_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ADJUSTED_MINUS_EIGHT, 0,
         0, 0, a0_s_template),
};
static SdsInstructionRule word_constant_operand_form CCM1Q_DATA_AT(word_constant_operand_form) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_BYTE_WITH_SIGN, 0,
         0, 0, empty_template_3);
static SdsInstructionRule signed_byte_constant_form[] CCM1Q_DATA_AT(signed_byte_constant_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_BYTE, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule long_constant_operand_form CCM1Q_DATA_AT(long_constant_operand_form) =
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_WORD_WITH_SIGN, 0,
         0, 0, empty_template_3);
static SdsInstructionRule signed_displacement_constant_forms[] CCM1Q_DATA_AT(signed_displacement_constant_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_WORD, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_LONG, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_BYTE_WITH_NEXT_LONG, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_BYTE_WITH_THIRD_LONG, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_WORD_WITH_NEXT_LONG, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_WORD_WITH_THIRD_LONG, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule signed_seven_bit_constant_form[] CCM1Q_DATA_AT(signed_seven_bit_constant_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_SEVEN_BITS, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule signed_six_bit_constant_form[] CCM1Q_DATA_AT(signed_six_bit_constant_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_SIX_BITS, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule signed_five_bit_constant_form[] CCM1Q_DATA_AT(signed_five_bit_constant_form) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_SIGNED_FIVE_BITS, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule quick_and_nibble_immediate_forms[] CCM1Q_DATA_AT(quick_and_nibble_immediate_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_THROUGH_EIGHT, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ADJUSTED_MINUS_EIGHT_THROUGH_MINUS_ONE, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_THROUGH_SIXTEEN, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule shift_count_and_float_zero_forms[] CCM1Q_DATA_AT(shift_count_and_float_zero_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_THROUGH_THIRTY_TWO, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_ZERO, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule float_one_constant_form[] CCM1Q_DATA_AT(float_one_constant_form) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_ONE, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule floating_immediate_forms[] CCM1Q_DATA_AT(floating_immediate_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_EXACT_SINGLE, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_EXACT_SINGLE, 0,
         0, 0, single_float_immediate_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_ANY_WIDE, 0,
         0, 0, wide_float_immediate_template),
};
static SdsInstructionRule constant_or_symbol_integers_and_pointers_forms[] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_1),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_WORD, 0,
         0, 0, ref_lowest_set_bit_template_2),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_WORD_LOW_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_WORD_HIGH_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_4),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_LONG, 0,
         0, 0, ref_lowest_set_bit_template_5),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_LONG_LOW_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_6),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_LONG_SECOND_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_7),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_LONG_THIRD_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_8),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_BIT_IN_LONG_HIGH_BYTE, 0,
         0, 0, ref_lowest_set_bit_template_9),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_1),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_WORD, 0,
         0, 0, ref_lowest_clear_bit_template_2),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_WORD_LOW_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_WORD_HIGH_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_4),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_LONG, 0,
         0, 0, ref_lowest_clear_bit_template_5),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_LONG_LOW_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_6),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_LONG_SECOND_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_7),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_LONG_THIRD_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_8),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_ONE_CLEAR_BIT_IN_LONG_HIGH_BYTE, 0,
         0, 0, ref_lowest_clear_bit_template_9),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *symbol_signed_word_operand_rules_table[] CCM1Q_DATA_AT(symbol_signed_word_operand_rules_table) = {
    &signed_word_symbol_rule,
    0
};
static SdsInstructionRule convert_or_symbol_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_or_symbol_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         symbol_signed_word_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *zero_constant_operand_rules_table[] CCM1Q_DATA_AT(zero_constant_operand_rules_table) = {
    &rule_constant_integers_and_pointers_forms,
    0
};
static const void * byte_constant_operand_choices CCM1Q_DATA_AT(byte_constant_operand_choices) = byte_constant_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_table) = {
    &one_constant_rule,
    0
};
static SdsInstructionRule *two_constant_operand_rules_table[] CCM1Q_DATA_AT(two_constant_operand_rules_table) = {
    &two_constant_rule,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table[] CCM1Q_DATA_AT(constant_operand_supplementary_table) = {
    &rule_constant_supplementary_forms,
    0
};
static SdsInstructionRule *four_constant_operand_rules_table[] CCM1Q_DATA_AT(four_constant_operand_rules_table) = {
    &four_constant_rule,
    0
};
static SdsInstructionRule *eight_constant_operand_rules_table[] CCM1Q_DATA_AT(eight_constant_operand_rules_table) = {
    &eight_constant_rule,
    0
};
static SdsInstructionRule *sixteen_constant_operand_rules_table[] CCM1Q_DATA_AT(sixteen_constant_operand_rules_table) = {
    &sixteen_constant_rule,
    0
};
static SdsInstructionRule *thirty_two_constant_operand_rules_table[] CCM1Q_DATA_AT(thirty_two_constant_operand_rules_table) = {
    &thirty_two_constant_rule,
    0
};
static SdsInstructionRule *adjusted_minus_one_constant_operand_rules_table[] CCM1Q_DATA_AT(adjusted_minus_one_constant_operand_rules_table) = {
    &adjusted_minus_one_constant_rule,
    0
};
static SdsInstructionRule *adjusted_minus_two_constant_operand_rules_table[] CCM1Q_DATA_AT(adjusted_minus_two_constant_operand_rules_table) = {
    &adjusted_minus_two_constant_rule,
    0
};
static SdsInstructionRule *adjusted_minus_four_constant_operand_rules_table[] CCM1Q_DATA_AT(adjusted_minus_four_constant_operand_rules_table) = {
    &adjusted_minus_four_constant_rule,
    0
};
static SdsInstructionRule *adjusted_minus_eight_constant_operand_rules_table[] CCM1Q_DATA_AT(adjusted_minus_eight_constant_operand_rules_table) = {
    &adjusted_minus_eight_constant_rule,
    0
};
static const void * word_constant_operand_choices CCM1Q_DATA_AT(word_constant_operand_choices) = word_constant_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *signed_byte_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_constant_operand_rules_table) = {
    &signed_byte_constant_rule,
    0
};
static const void * long_constant_operand_choices CCM1Q_DATA_AT(long_constant_operand_choices) = long_constant_operand_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *operand_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_integers_and_pointers_operand_rules_table) = {
    &signed_word_constant_rule,
    &signed_word_symbol_rule,
    &use_signed_word_symbol_as_long_rule,
    0
};
static SdsInstructionRule *constant_or_symbol_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_operand_rules_table) = {
    &long_constant_rule,
    &long_conversion_symbol_rule,
    0
};
static uint8_t constant_or_symbol_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *signed_byte_with_next_long_constant_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_with_next_long_constant_operand_rules_table) = {
    &signed_byte_with_next_long_constant_rule,
    0
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(compiler_empty_template_2, empty_operand_template_storage, 0)
CCM1Q_DATA_ALIAS(ref_left_operand_template, left_operand_template, 0)
CCM1Q_DATA_ALIAS(empty_template_3, operand_placeholder_templates, 5)
CCM1Q_DATA_ALIAS(a0_s_template, a0_s, 0)
CCM1Q_DATA_ALIAS(lz_template, text_l_z, 0)
CCM1Q_DATA_ALIAS(lz_0_template, text_l_z_2, 0)
CCM1Q_DATA_ALIAS(register_rule_d2, register_allocation_forms, 48)
CCM1Q_DATA_ALIAS(register_rule_d3, register_allocation_forms, 72)
CCM1Q_DATA_ALIAS(register_rule_d4, register_allocation_forms, 96)
CCM1Q_DATA_ALIAS(register_rule_d5, register_allocation_forms, 120)
CCM1Q_DATA_ALIAS(register_rule_d6, register_allocation_forms, 144)
CCM1Q_DATA_ALIAS(register_rule_d7, register_allocation_forms, 168)
CCM1Q_DATA_ALIAS(register_rule_a2, register_allocation_forms, 240)
CCM1Q_DATA_ALIAS(register_rule_a3, register_allocation_forms, 264)
CCM1Q_DATA_ALIAS(register_rule_a4, register_allocation_forms, 288)
CCM1Q_DATA_ALIAS(register_rule_a5, register_allocation_forms, 312)
CCM1Q_DATA_ALIAS(register_rule_a6, register_allocation_forms, 336)
CCM1Q_DATA_ALIAS(register_rule_fp2, register_allocation_forms, 432)
CCM1Q_DATA_ALIAS(register_rule_fp3, register_allocation_forms, 456)
CCM1Q_DATA_ALIAS(register_rule_fp4, register_allocation_forms, 480)
CCM1Q_DATA_ALIAS(register_rule_fp5, register_allocation_forms, 504)
CCM1Q_DATA_ALIAS(register_rule_fp6, register_allocation_forms, 528)
CCM1Q_DATA_ALIAS(register_rule_fp7, register_allocation_forms, 552)
CCM1Q_DATA_ALIAS(d0_operand_rule, register_operand_forms, 0)
CCM1Q_DATA_ALIAS(d1_operand_rule, register_operand_forms, 24)
CCM1Q_DATA_ALIAS(count_scratch_register, register_operand_forms, 30)
CCM1Q_DATA_ALIAS(d2_operand_rule, register_operand_forms, 48)
CCM1Q_DATA_ALIAS(d3_operand_rule, register_operand_forms, 72)
CCM1Q_DATA_ALIAS(d4_operand_rule, register_operand_forms, 96)
CCM1Q_DATA_ALIAS(d5_operand_rule, register_operand_forms, 120)
CCM1Q_DATA_ALIAS(d6_operand_rule, register_operand_forms, 144)
CCM1Q_DATA_ALIAS(d7_operand_rule, register_operand_forms, 168)
CCM1Q_DATA_ALIAS(a0_operand_rule, register_operand_forms, 192)
CCM1Q_DATA_ALIAS(index_scratch_register, register_operand_forms, 198)
CCM1Q_DATA_ALIAS(a1_operand_rule, register_operand_forms, 216)
CCM1Q_DATA_ALIAS(a2_operand_rule, register_operand_forms, 240)
CCM1Q_DATA_ALIAS(a3_operand_rule, register_operand_forms, 264)
CCM1Q_DATA_ALIAS(a4_operand_rule, register_operand_forms, 288)
CCM1Q_DATA_ALIAS(a5_operand_rule, register_operand_forms, 312)
CCM1Q_DATA_ALIAS(a6_operand_rule, register_operand_forms, 336)
CCM1Q_DATA_ALIAS(a7_operand_rule, register_operand_forms, 360)
CCM1Q_DATA_ALIAS(fp0_operand_rule, register_operand_forms, 384)
CCM1Q_DATA_ALIAS(fp1_operand_rule, register_operand_forms, 408)
CCM1Q_DATA_ALIAS(fp2_operand_rule, register_operand_forms, 432)
CCM1Q_DATA_ALIAS(fp3_operand_rule, register_operand_forms, 456)
CCM1Q_DATA_ALIAS(fp4_operand_rule, register_operand_forms, 480)
CCM1Q_DATA_ALIAS(fp5_operand_rule, register_operand_forms, 504)
CCM1Q_DATA_ALIAS(fp6_operand_rule, register_operand_forms, 528)
CCM1Q_DATA_ALIAS(fp7_operand_rule, register_operand_forms, 552)
CCM1Q_DATA_ALIAS(d0_operand_rules, d0_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(d1_operand_rules, d1_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(compiler_register_integers_and_pointers_operand_rules, register_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(compiler_register_word_or_long_integers_and_pointers_operand_rules, register_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(link_address_operand_rules, alternate_register_operand_choices, 0)
CCM1Q_DATA_ALIAS(floating_register_operand_rules, register_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(byte_via_data_register_rule, delegate_byte_integers_forms, 0)
CCM1Q_DATA_ALIAS(signed_byte_via_data_register_rule, delegate_byte_integers_forms, 24)
CCM1Q_DATA_ALIAS(unsigned_byte_via_data_register_rule, delegate_byte_integers_forms, 48)
CCM1Q_DATA_ALIAS(delegate_byte_integers_operand_rules, delegate_byte_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_unsigned_byte_operand_rules, delegate_unsigned_byte_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_via_data_register_rule, delegate_words_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(signed_word_via_data_register_rule, delegate_words_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_data_register_rule, delegate_words_and_pointers_forms, 48)
CCM1Q_DATA_ALIAS(word_via_data_register_operand_rules, word_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_via_data_register_operand_rules, signed_word_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_unsigned_words_and_pointers_operand_rules, delegate_unsigned_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_via_data_register_rule, delegate_longs_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(signed_long_via_data_register_rule, delegate_longs_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_data_register_rule, delegate_longs_and_pointers_forms, 48)
CCM1Q_DATA_ALIAS(long_via_data_register_operand_rules, long_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_via_data_register_operand_rules, signed_long_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_data_register_operand_rules, unsigned_long_or_pointer_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(integer_register_delegate_form_data, integer_register_delegate_form, 0)
CCM1Q_DATA_ALIAS(signed_integer_via_d0_rule, delegate_signed_integers_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_integer_or_pointer_via_d0_rule, delegate_signed_integers_forms, 24)
CCM1Q_DATA_ALIAS(long_via_d0_rule, delegate_signed_integers_forms, 48)
CCM1Q_DATA_ALIAS(signed_byte_via_d0_rule, delegate_signed_integers_forms, 72)
CCM1Q_DATA_ALIAS(unsigned_byte_via_d0_rule, delegate_signed_integers_forms, 96)
CCM1Q_DATA_ALIAS(signed_word_via_d0_rule, delegate_signed_integers_forms, 120)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_d0_rule, delegate_signed_integers_forms, 144)
CCM1Q_DATA_ALIAS(signed_long_via_d0_rule, delegate_signed_integers_forms, 168)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_d0_rule, delegate_signed_integers_forms, 192)
CCM1Q_DATA_ALIAS(integer_register_delegate_choices_rules, integer_register_delegate_choices, 0)
CCM1Q_DATA_ALIAS(delegate_signed_integers_operand_rules, delegate_signed_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_unsigned_integers_and_pointers_operand_rules, delegate_unsigned_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_via_d0_operand_rules, long_via_d0_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_via_d0_operand_rules, operand_delegate_rules, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_via_d0_operand_rules, unsigned_byte_via_d0_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_via_d0_operand_rules, signed_word_via_d0_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_d0_operand_rules, unsigned_word_or_pointer_via_d0_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_signed_long_operand_rules, delegate_signed_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_unsigned_longs_and_pointers_operand_rules, delegate_unsigned_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_via_d1_rule, d1_long_type_filters, 0)
CCM1Q_DATA_ALIAS(signed_long_via_d1_rule, d1_long_type_filters, 24)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_d1_rule, d1_long_type_filters, 48)
CCM1Q_DATA_ALIAS(long_via_d1_operand_rules, long_via_d1_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_via_d1_operand_rules, signed_long_via_d1_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_d1_operand_rules, unsigned_long_or_pointer_via_d1_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_via_address_register_rule, word_address_register_delegate_forms, 0)
CCM1Q_DATA_ALIAS(signed_word_via_address_register_rule, word_address_register_delegate_forms, 24)
CCM1Q_DATA_ALIAS(delegate_words_and_pointers_operand_rules, delegate_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_via_address_register_rule, long_address_register_delegate_form, 0)
CCM1Q_DATA_ALIAS(long_via_address_register_operand_rules, long_via_address_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(a0_or_a1_operand_rules, operand_register_rules, 0)
CCM1Q_DATA_ALIAS(a6_operand_rules, a6_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_via_data_register_operand_rules, byte_via_data_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_signed_word_operand_rules, delegate_signed_word_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_data_or_address_register_operand_rules, word_data_or_address_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_longs_and_pointers_operand_rules, delegate_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(single_float_via_float_register_rule, floating_register_delegate_forms, 0)
CCM1Q_DATA_ALIAS(wide_float_via_float_register_rule, floating_register_delegate_forms, 24)
CCM1Q_DATA_ALIAS(single_float_via_float_register_operand_rules, single_float_via_float_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_float_via_float_register_operand_rules, wide_float_via_float_register_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(result_rule_override_operand_rules, result_rule_override_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(use_signed_word_register_as_long_rule, convert_or_delegate_longs_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(signed_word_index_for_long_address_rule, convert_or_delegate_longs_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(convert_or_delegate_longs_and_pointers_operand_rules, convert_or_delegate_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(empty_long_operand_form_data, empty_long_operand_form, 0)
CCM1Q_DATA_ALIAS(empty_long_register_operand_form_data, empty_long_register_operand_form, 0)
CCM1Q_DATA_ALIAS(empty_single_float_operand_form_data, empty_single_float_operand_form, 0)
CCM1Q_DATA_ALIAS(empty_single_float_alternate_operand_form_data, empty_single_float_alternate_operand_form, 0)
CCM1Q_DATA_ALIAS(empty_wide_float_operand_form_data, empty_wide_float_operand_form, 0)
CCM1Q_DATA_ALIAS(empty_wide_float_alternate_operand_form_data, empty_wide_float_alternate_operand_form, 0)
CCM1Q_DATA_ALIAS(integer_no_value_rule, no_value_word_or_long_integers_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(integer_no_value_preferred_rule, no_value_word_or_long_integers_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(integer_no_value_high_priority_rule, no_value_word_or_long_integers_and_pointers_forms, 48)
CCM1Q_DATA_ALIAS(integer_no_value_rules, operand_no_value_rules, 0)
CCM1Q_DATA_ALIAS(integer_no_value_preferred_rules, integer_no_value_preferred_rules_table, 0)
CCM1Q_DATA_ALIAS(integer_no_value_high_priority_rules, integer_no_value_high_priority_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_constant_integers_and_pointers_forms, constant_integers_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(byte_constant_operand_form_data, byte_constant_operand_form, 0)
CCM1Q_DATA_ALIAS(one_constant_rule, one_and_two_constant_forms, 0)
CCM1Q_DATA_ALIAS(two_constant_rule, one_and_two_constant_forms, 24)
CCM1Q_DATA_ALIAS(rule_constant_supplementary_forms, constant_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(four_constant_rule, power_of_two_and_negative_constant_forms, 0)
CCM1Q_DATA_ALIAS(eight_constant_rule, power_of_two_and_negative_constant_forms, 24)
CCM1Q_DATA_ALIAS(sixteen_constant_rule, power_of_two_and_negative_constant_forms, 48)
CCM1Q_DATA_ALIAS(thirty_two_constant_rule, power_of_two_and_negative_constant_forms, 72)
CCM1Q_DATA_ALIAS(adjusted_minus_one_constant_rule, power_of_two_and_negative_constant_forms, 96)
CCM1Q_DATA_ALIAS(adjusted_minus_two_constant_rule, power_of_two_and_negative_constant_forms, 120)
CCM1Q_DATA_ALIAS(adjusted_minus_four_constant_rule, power_of_two_and_negative_constant_forms, 144)
CCM1Q_DATA_ALIAS(adjusted_minus_eight_constant_rule, adjusted_minus_eight_constant_form, 0)
CCM1Q_DATA_ALIAS(word_constant_operand_form_data, word_constant_operand_form, 0)
CCM1Q_DATA_ALIAS(signed_byte_constant_rule, signed_byte_constant_form, 0)
CCM1Q_DATA_ALIAS(long_constant_operand_form_data, long_constant_operand_form, 0)
CCM1Q_DATA_ALIAS(signed_word_constant_rule, signed_displacement_constant_forms, 0)
CCM1Q_DATA_ALIAS(long_constant_rule, signed_displacement_constant_forms, 24)
CCM1Q_DATA_ALIAS(signed_byte_with_next_long_constant_rule, signed_displacement_constant_forms, 48)
CCM1Q_DATA_ALIAS(signed_byte_with_third_long_constant_rule, signed_displacement_constant_forms, 72)
CCM1Q_DATA_ALIAS(signed_word_with_next_long_constant_rule, signed_displacement_constant_forms, 96)
CCM1Q_DATA_ALIAS(signed_word_with_third_long_constant_rule, signed_displacement_constant_forms, 120)
CCM1Q_DATA_ALIAS(signed_seven_bits_constant_rule, signed_seven_bit_constant_form, 0)
CCM1Q_DATA_ALIAS(signed_six_bits_constant_rule, signed_six_bit_constant_form, 0)
CCM1Q_DATA_ALIAS(signed_five_bits_constant_rule, signed_five_bit_constant_form, 0)
CCM1Q_DATA_ALIAS(one_through_eight_constant_rule, quick_and_nibble_immediate_forms, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_eight_through_minus_one_constant_rule, quick_and_nibble_immediate_forms, 24)
CCM1Q_DATA_ALIAS(one_through_sixteen_constant_rule, quick_and_nibble_immediate_forms, 48)
CCM1Q_DATA_ALIAS(rule_operand_constant_form, shift_count_and_float_zero_forms, 0)
CCM1Q_DATA_ALIAS(float_zero_constant_rule, shift_count_and_float_zero_forms, 24)
CCM1Q_DATA_ALIAS(float_one_constant_rule, float_one_constant_form, 0)
CCM1Q_DATA_ALIAS(float_exact_single_constant_rule, floating_immediate_forms, 0)
CCM1Q_DATA_ALIAS(rule_single_float_constant_form, floating_immediate_forms, 24)
CCM1Q_DATA_ALIAS(rule_wide_float_constant_form, floating_immediate_forms, 48)
CCM1Q_DATA_ALIAS(byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(word_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(word_low_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 48)
CCM1Q_DATA_ALIAS(word_high_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 72)
CCM1Q_DATA_ALIAS(long_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 96)
CCM1Q_DATA_ALIAS(long_low_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 120)
CCM1Q_DATA_ALIAS(long_second_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 144)
CCM1Q_DATA_ALIAS(long_third_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 168)
CCM1Q_DATA_ALIAS(long_high_byte_set_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 192)
CCM1Q_DATA_ALIAS(byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 216)
CCM1Q_DATA_ALIAS(word_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 240)
CCM1Q_DATA_ALIAS(word_low_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 264)
CCM1Q_DATA_ALIAS(word_high_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 288)
CCM1Q_DATA_ALIAS(long_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 312)
CCM1Q_DATA_ALIAS(long_low_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 336)
CCM1Q_DATA_ALIAS(long_second_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 360)
CCM1Q_DATA_ALIAS(long_third_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 384)
CCM1Q_DATA_ALIAS(long_high_byte_clear_bit_constant_rule, constant_or_symbol_integers_and_pointers_forms, 408)
CCM1Q_DATA_ALIAS(signed_word_symbol_rule, constant_or_symbol_integers_and_pointers_forms, 432)
CCM1Q_DATA_ALIAS(symbol_signed_word_operand_rules, symbol_signed_word_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(use_signed_word_symbol_as_long_rule, convert_or_symbol_longs_and_pointers_forms, 0)
CCM1Q_DATA_ALIAS(long_conversion_symbol_rule, convert_or_symbol_longs_and_pointers_forms, 24)
CCM1Q_DATA_ALIAS(zero_constant_operand_rules, zero_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(constant_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(two_constant_operand_rules, two_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(three_constant_operand_rules, constant_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(four_constant_operand_rules, four_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(eight_constant_operand_rules, eight_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(sixteen_constant_operand_rules, sixteen_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(thirty_two_constant_operand_rules, thirty_two_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_one_constant_operand_rules, adjusted_minus_one_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_two_constant_operand_rules, adjusted_minus_two_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_four_constant_operand_rules, adjusted_minus_four_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjusted_minus_eight_constant_operand_rules, adjusted_minus_eight_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_constant_operand_rules, signed_byte_constant_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(operand_integers_and_pointers_operand_rules, operand_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(constant_or_symbol_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_with_next_long_constant_operand_rules, signed_byte_with_next_long_constant_operand_rules_table, 0)
