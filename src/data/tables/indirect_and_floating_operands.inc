/* Memory operands, floating-point forms and alternate registers. */

static SdsInstructionRule *symbol_or_constant_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_table) = {
    &absolute_word_symbol_rule,
    &long_immediate_symbol_rule,
    &word_effective_address_constant_rule,
    &long_sized_constant_rule,
    0
};
static uint8_t symbol_or_constant_words_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule pc_relative_symbol_operand_forms[] CCM1Q_DATA_AT(pc_relative_symbol_operand_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_PC_RELATIVE_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *pc_relative_symbol_only_operand_rules_table[] CCM1Q_DATA_AT(pc_relative_symbol_only_operand_rules_table) = {
    &rule_pc_relative_symbol_operand_forms,
    0
};
static SdsInstructionRule *operand_symbol_or_pc_relative_symbol_rules[] CCM1Q_DATA_AT(operand_symbol_or_pc_relative_symbol_rules) = {
    &word_symbol_rule,
    &long_immediate_symbol_rule,
    &rule_pc_relative_symbol_operand_forms,
    0
};
static SdsInstructionRule pc_relative_symbol_address_forms[] CCM1Q_DATA_AT(pc_relative_symbol_address_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_PC_RELATIVE_SYMBOL, 0, 0,
         0, 0, a0_zpc_template),
};
static SdsInstructionRule *pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_pc_relative_symbol_address_forms,
    0
};
static SdsInstructionRule indirection_all_matchable_forms[] CCM1Q_DATA_AT(indirection_all_matchable_forms) = {
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         compiler_register_word_or_long_integers_and_pointers_operand_rules, 0, ref_indirect_left_operand_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         base_displacement_operand_rules, 0, l0_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         suppressed_base_index_operand_rules, 0, l0_0_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         register_displacement_operand_rules, 0, l0_1_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         indexed_displacement_operand_rules, 0, l0_2_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         delegate_word_or_long_integers_and_pointers_operand_rules, 0, l0_3_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         adjacent_long_indexed_displacement_operand_rules, 0, l0_4_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         third_long_indexed_displacement_operand_rules, 0, l0_5_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         adjacent_long_indexed_fallback_operand_rules, 0, l0_6_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         third_long_indexed_fallback_operand_rules, 0, l0_7_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         immediate_displacement_operand_rules, 0, l0_8_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         word_postincrement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule indirection_supplementary_forms[] CCM1Q_DATA_AT(indirection_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         long_postincrement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         long_postincrement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         double_postincrement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule indirection_byte_integers_forms[] CCM1Q_DATA_AT(indirection_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         word_predecrement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule long_and_float_predecrement_forms[] CCM1Q_DATA_AT(long_and_float_predecrement_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         long_predecrement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         long_predecrement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         double_predecrement_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule single_float_indirect_register_form CCM1Q_DATA_AT(single_float_indirect_register_form) =
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_register_delegate_choices_rules, 0, indirect_address_register_template);
static SdsInstructionRule wide_float_indirect_register_form CCM1Q_DATA_AT(wide_float_indirect_register_form) =
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_register_delegate_choices_rules, 0, alternate_indirect_address_register_template);
static SdsInstructionRule aggregate_and_function_indirection_forms[] CCM1Q_DATA_AT(aggregate_and_function_indirection_forms) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         a0_or_a1_operand_rules, 0, ref_grouped_address_indirect_template),
    RULE(M68K_CLASS_FUNCTION, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         absolute_or_pc_relative_symbol_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule constant_or_delegate_byte_integers_forms[] CCM1Q_DATA_AT(constant_or_delegate_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_BYTE_WITH_SIGN, 0,
         0, 0, a0_5_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_WORD_WITH_SIGN, 0,
         0, 0, a0_6_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_sized_symbol_or_constant_rules, 0, ref_immediate_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_LONG, 0,
         0, 0, a0_7_template),
};
static SdsInstructionRule delegate_or_constant_supplementary_forms[] CCM1Q_DATA_AT(delegate_or_constant_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_sized_symbol_or_constant_rules, 0, ref_immediate_left_operand_alternate_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_EXACT_SINGLE, 0,
         0, 0, single_float_zero_immediate_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, M68K_CONST_FLOAT_ANY_WIDE, 0,
         0, 0, wide_float_zero_immediate_template),
};
static SdsInstructionRule indexed_and_symbolic_address_delegate_forms[] CCM1Q_DATA_AT(indexed_and_symbolic_address_delegate_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         base_displacement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indexed_displacement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         base_displacement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indexed_displacement_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *constant_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(constant_byte_integers_operand_rules_table) = {
    &byte_effective_address_constant_rule,
    0
};
static SdsInstructionRule *constant_or_delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_delegate_words_and_pointers_operand_rules_table) = {
    &word_displacement_constant_rule,
    &word_immediate_symbol_or_constant_rule,
    0
};
static uint8_t constant_or_delegate_words_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_delegate_words_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *constant_or_delegate_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_delegate_longs_and_pointers_operand_rules_table) = {
    &long_effective_address_constant_rule,
    &rule_long_delegate_form,
    0
};
static uint8_t constant_or_delegate_longs_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_delegate_longs_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *indirection_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(indirection_byte_integers_operand_rules_table) = {
    &byte_postincrement_indirect_rule,
    0
};
static SdsInstructionRule *indirection_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_words_and_pointers_operand_rules_table) = {
    &word_postincrement_indirect_rule,
    0
};
static SdsInstructionRule *indirection_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_longs_and_pointers_operand_rules_table) = {
    &rule_long_indirection_form,
    0
};
static const void * single_float_indirect_operand_choices CCM1Q_DATA_AT(single_float_indirect_operand_choices) = single_float_d0_indirect_rule;
CCM1Q_ZERO_SPAN(4);
static const void * wide_float_indirect_operand_choices CCM1Q_DATA_AT(wide_float_indirect_operand_choices) = wide_float_indirect_register_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *indirection_aggregate_or_member_pointer_operand_rules_table[] CCM1Q_DATA_AT(indirection_aggregate_or_member_pointer_operand_rules_table) = {
    &rule_operand_indirection_form,
    0
};
static SdsInstructionRule *operand_indirection_rules[] CCM1Q_DATA_AT(operand_indirection_rules) = {
    &function_symbol_indirect_rule,
    0
};
static SdsInstructionRule *indirection_all_matchable_operand_rules_table[] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_table) = {
    &symbol_or_absolute_constant_indirect_rule,
    &indexed_displacement_indirect_rule,
    &base_displacement_indirect_rule,
    &indexed_displacement_fallback_indirect_rule,
    &address_register_indirect_rule,
    0
};
static SdsInstructionRule *adjacent_long_indirect_operand_rules_table[] CCM1Q_DATA_AT(adjacent_long_indirect_operand_rules_table) = {
    &symbol_or_absolute_constant_indirect_rule,
    &adjacent_long_indexed_indirect_rule,
    &suppressed_base_index_indirect_rule,
    &adjacent_long_indexed_fallback_indirect_rule,
    &address_register_indirect_rule,
    0
};
static const void * indirect_operand_variants[5] CCM1Q_DATA_AT(indirect_operand_variants) = {
    &symbol_or_absolute_constant_indirect_rule, &third_long_indexed_indirect_rule, &register_displacement_indirect_rule,
    &third_long_indexed_fallback_indirect_rule, &address_register_indirect_rule,
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *indirect_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(indirect_or_pc_relative_operand_rules_table) = {
    &symbol_or_absolute_constant_indirect_rule,
    &indexed_displacement_indirect_rule,
    &base_displacement_indirect_rule,
    &indexed_displacement_fallback_indirect_rule,
    &address_register_indirect_rule,
    &pc_relative_symbol_indirect_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *adjacent_long_indirect_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(adjacent_long_indirect_or_pc_relative_operand_rules_table) = {
    &symbol_or_absolute_constant_indirect_rule,
    &adjacent_long_indexed_indirect_rule,
    &suppressed_base_index_indirect_rule,
    &adjacent_long_indexed_fallback_indirect_rule,
    &address_register_indirect_rule,
    &pc_relative_symbol_indirect_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *third_long_indirect_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(third_long_indirect_or_pc_relative_operand_rules_table) = {
    &symbol_or_absolute_constant_indirect_rule,
    &third_long_indexed_indirect_rule,
    &register_displacement_indirect_rule,
    &third_long_indexed_fallback_indirect_rule,
    &address_register_indirect_rule,
    &pc_relative_symbol_indirect_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *immediate_displacement_indirect_operand_rules_table[] CCM1Q_DATA_AT(immediate_displacement_indirect_operand_rules_table) = {
    &immediate_displacement_indirect_rule,
    0
};
static SdsInstructionRule scalar_memory_delegate_forms[] CCM1Q_DATA_AT(scalar_memory_delegate_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule long_and_float_memory_delegate_forms[] CCM1Q_DATA_AT(long_and_float_memory_delegate_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule function_indirection_delegate_form CCM1Q_DATA_AT(function_indirection_delegate_form) =
    RULE(M68K_CLASS_FUNCTION, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule aggregate_memory_delegate_forms[] CCM1Q_DATA_AT(aggregate_memory_delegate_forms) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule aggregate_indirection_delegate_form CCM1Q_DATA_AT(aggregate_indirection_delegate_form) =
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule aggregate_alternate_indirection_delegate_form CCM1Q_DATA_AT(aggregate_alternate_indirection_delegate_form) =
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         indirect_operand_variants_rules, 0, ref_left_operand_template);
static SdsInstructionRule bit_field_memory_delegate_form[] CCM1Q_DATA_AT(bit_field_memory_delegate_form) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule scalar_memory_or_pc_relative_delegate_forms[] CCM1Q_DATA_AT(scalar_memory_or_pc_relative_delegate_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule word_operand_delegate_form CCM1Q_DATA_AT(word_operand_delegate_form) =
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule long_memory_or_pc_relative_delegate_form[] CCM1Q_DATA_AT(long_memory_or_pc_relative_delegate_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule unsigned_long_indirection_delegate_form CCM1Q_DATA_AT(unsigned_long_indirection_delegate_form) =
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule aggregate_and_bit_field_address_delegate_forms[] CCM1Q_DATA_AT(aggregate_and_bit_field_address_delegate_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_FUNCTION, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         adjacent_long_indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         third_long_indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirect_or_pc_relative_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *operand_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(operand_byte_integers_operand_rules_table) = {
    &byte_effective_address_constant_rule,
    &byte_predecrement_indirect_rule,
    &byte_postincrement_indirect_rule,
    &byte_via_memory_or_pc_relative_rule,
    &byte_via_data_register_rule,
    0
};
static SdsInstructionRule *operand_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_words_and_pointers_operand_rules_table) = {
    &word_displacement_constant_rule,
    &word_immediate_symbol_or_constant_rule,
    &word_predecrement_indirect_rule,
    &word_postincrement_indirect_rule,
    &word_via_memory_or_pc_relative_rule,
    &word_via_data_register_rule,
    &word_via_address_register_rule,
    0
};
static SdsInstructionRule *operand_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_longs_and_pointers_operand_rules_table) = {
    &long_effective_address_constant_rule,
    &rule_long_delegate_form,
    &long_predecrement_indirect_rule,
    &rule_long_indirection_form,
    &long_via_memory_or_pc_relative_rule,
    &long_via_data_register_rule,
    &long_via_address_register_rule,
    0
};
static SdsInstructionRule *indirection_or_delegate_single_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_or_delegate_single_float_operand_rules_table) = {
    &rule_single_float_indirection_form,
    &single_float_postincrement_indirect_rule,
    &rule_single_float_delegate_form,
    0
};
static SdsInstructionRule *delegate_single_float_operand_rules_table[] CCM1Q_DATA_AT(delegate_single_float_operand_rules_table) = {
    &rule_single_float_delegate_form,
    0
};
static SdsInstructionRule *wide_float_push_source_rules_table[] CCM1Q_DATA_AT(wide_float_push_source_rules_table) = {
    &rule_wide_float_delegate_form,
    0
};
static SdsInstructionRule *single_float_source_operand_rules_table[] CCM1Q_DATA_AT(single_float_source_operand_rules_table) = {
    &single_float_immediate_constant_rule,
    &rule_single_float_indirection_form,
    &single_float_postincrement_indirect_rule,
    &rule_single_float_delegate_form,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *wide_float_source_operand_rules_table[] CCM1Q_DATA_AT(wide_float_source_operand_rules_table) = {
    &wide_float_immediate_constant_rule,
    &wide_float_predecrement_indirect_rule,
    &wide_float_postincrement_indirect_rule,
    &rule_wide_float_delegate_form,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *single_float_fmove_store_operand_rules_table[] CCM1Q_DATA_AT(single_float_fmove_store_operand_rules_table) = {
    &rule_single_float_indirection_form,
    &single_float_postincrement_indirect_rule,
    &single_float_via_memory_rule,
    0
};
static SdsInstructionRule *double_fmove_store_operand_rules_table[] CCM1Q_DATA_AT(double_fmove_store_operand_rules_table) = {
    &wide_float_predecrement_indirect_rule,
    &wide_float_postincrement_indirect_rule,
    &wide_float_via_adjacent_long_memory_rule,
    0
};
static SdsInstructionRule delegate_unsigned_byte_forms[] CCM1Q_DATA_AT(delegate_unsigned_byte_forms) = {
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_byte_integers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_words_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *unsigned_byte_via_byte_operand_rules_table[] CCM1Q_DATA_AT(unsigned_byte_via_byte_operand_rules_table) = {
    &unsigned_byte_via_byte_operand_rule,
    0
};
static SdsInstructionRule *unsigned_word_or_pointer_via_word_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_or_pointer_via_word_operand_rules_table) = {
    &unsigned_word_or_pointer_via_word_operand_rule,
    0
};
static SdsInstructionRule *byte_logical_operand_rules_table[] CCM1Q_DATA_AT(byte_logical_operand_rules_table) = {
    &byte_effective_address_constant_rule,
    &byte_predecrement_indirect_rule,
    &byte_postincrement_indirect_rule,
    &byte_via_memory_or_pc_relative_rule,
    &byte_via_data_register_rule,
    0
};
static SdsInstructionRule delegate_signed_byte_forms[] CCM1Q_DATA_AT(delegate_signed_byte_forms) = {
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         byte_logical_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         byte_logical_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *signed_byte_via_byte_logical_operand_rules_table[] CCM1Q_DATA_AT(signed_byte_via_byte_logical_operand_rules_table) = {
    &signed_byte_via_byte_logical_operand_rule,
    0
};
static SdsInstructionRule *unsigned_byte_via_byte_logical_operand_rules_table[] CCM1Q_DATA_AT(unsigned_byte_via_byte_logical_operand_rules_table) = {
    &unsigned_byte_via_byte_logical_operand_rule,
    0
};
static SdsInstructionRule *word_data_operand_rules_table[] CCM1Q_DATA_AT(word_data_operand_rules_table) = {
    &word_displacement_constant_rule,
    &word_immediate_symbol_or_constant_rule,
    &word_predecrement_indirect_rule,
    &word_postincrement_indirect_rule,
    &word_via_memory_or_pc_relative_rule,
    &word_via_data_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule delegate_signed_word_forms[] CCM1Q_DATA_AT(delegate_signed_word_forms) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_data_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_data_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *signed_word_via_word_data_operand_rules_table[] CCM1Q_DATA_AT(signed_word_via_word_data_operand_rules_table) = {
    &signed_word_via_word_data_operand_rule,
    0
};
static SdsInstructionRule *unsigned_word_or_pointer_via_word_data_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_or_pointer_via_word_data_operand_rules_table) = {
    &unsigned_word_or_pointer_via_word_data_operand_rule,
    0
};
static SdsInstructionRule *long_data_operand_rules_table[] CCM1Q_DATA_AT(long_data_operand_rules_table) = {
    &long_effective_address_constant_rule,
    &rule_long_delegate_form,
    &long_predecrement_indirect_rule,
    &rule_long_indirection_form,
    &long_via_memory_or_pc_relative_rule,
    &long_via_data_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule signed_long_data_operand_delegate_form[] CCM1Q_DATA_AT(signed_long_data_operand_delegate_form) = {
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_data_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule unsigned_long_data_operand_delegate_form[] CCM1Q_DATA_AT(unsigned_long_data_operand_delegate_form) = {
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         long_data_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *signed_long_via_long_data_operand_rules_table[] CCM1Q_DATA_AT(signed_long_via_long_data_operand_rules_table) = {
    &signed_long_via_long_data_operand_rule,
    0
};
static SdsInstructionRule *unsigned_long_or_pointer_via_long_data_operand_rules_table[] CCM1Q_DATA_AT(unsigned_long_or_pointer_via_long_data_operand_rules_table) = {
    &unsigned_long_or_pointer_via_long_data_operand_rule,
    0
};
static SdsInstructionRule *indirection_operand_supplementary_table[] CCM1Q_DATA_AT(indirection_operand_supplementary_table) = {
    &byte_predecrement_indirect_rule,
    &byte_postincrement_indirect_rule,
    &byte_via_memory_rule,
    &byte_via_data_register_rule,
    0
};
static uint8_t indirection_operand_supplementary_table_storage[12] CCM1Q_DATA_AT(indirection_operand_supplementary_table_storage) = {
    0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00,
};
static const void * indirect_operand_delegate_choices CCM1Q_DATA_AT(indirect_operand_delegate_choices) = compiler_indirection_or_delegate_byte_integers_operand_rules;
CCM1Q_ZERO_SPAN(4);
static const void * indirect_operand_delegate_template CCM1Q_DATA_AT(indirect_operand_delegate_template) = ref_left_operand_template;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule unsigned_byte_operand_delegate_form CCM1Q_DATA_AT(unsigned_byte_operand_delegate_form) =
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_indirection_or_delegate_byte_integers_operand_rules, 0, ref_left_operand_template);
static const void * signed_word_delegate_operand_choices CCM1Q_DATA_AT(signed_word_delegate_operand_choices) = indirection_operand_supplementary_table_word_6_data;
CCM1Q_ZERO_SPAN(4);
static const void * unsigned_byte_delegate_operand_choices CCM1Q_DATA_AT(unsigned_byte_delegate_operand_choices) = unsigned_byte_operand_delegate_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *word_alterable_data_operand_rules_table[] CCM1Q_DATA_AT(word_alterable_data_operand_rules_table) = {
    &word_predecrement_indirect_rule,
    &word_postincrement_indirect_rule,
    &word_via_memory_rule,
    &word_via_data_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule signed_word_operand_delegate_form CCM1Q_DATA_AT(signed_word_operand_delegate_form) =
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_alterable_data_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule unsigned_word_operand_delegate_form CCM1Q_DATA_AT(unsigned_word_operand_delegate_form) =
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         word_alterable_data_operand_rules, 0, ref_left_operand_template);
static const void * unsigned_word_delegate_operand_choices CCM1Q_DATA_AT(unsigned_word_delegate_operand_choices) = signed_word_operand_delegate_form_data;
CCM1Q_ZERO_SPAN(4);
static const void * unsigned_word_indirect_operand_choices CCM1Q_DATA_AT(unsigned_word_indirect_operand_choices) = unsigned_word_operand_delegate_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *alternate_indirect_long_operand_rules_table[] CCM1Q_DATA_AT(alternate_indirect_long_operand_rules_table) = {
    &long_predecrement_indirect_rule,
    &rule_long_indirection_form,
    &long_via_memory_rule,
    &long_via_data_register_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule signed_long_indirect_destination_form CCM1Q_DATA_AT(signed_long_indirect_destination_form) =
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule unsigned_long_operand_delegate_form CCM1Q_DATA_AT(unsigned_long_operand_delegate_form) =
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         compiler_indirection_or_delegate_longs_and_pointers_operand_rules, 0, ref_left_operand_template);
static SdsInstructionRule *signed_long_indirect_destination_rules_table[] CCM1Q_DATA_AT(signed_long_indirect_destination_rules_table) = {
    &signed_long_indirect_destination_rule,
    0
};
static SdsInstructionRule *unsigned_long_indirect_destination_rules_table[] CCM1Q_DATA_AT(unsigned_long_indirect_destination_rules_table) = {
    &unsigned_long_indirect_destination_rule,
    0
};
static SdsInstructionRule *operand_indirection_or_delegate_rules[] CCM1Q_DATA_AT(operand_indirection_or_delegate_rules) = {
    &rule_single_float_indirection_form,
    &single_float_postincrement_indirect_rule,
    &single_float_via_memory_rule,
    0
};
static SdsInstructionRule *wide_float_via_adjacent_long_memory_operand_rules_table[] CCM1Q_DATA_AT(wide_float_via_adjacent_long_memory_operand_rules_table) = {
    &wide_float_via_adjacent_long_memory_rule,
    0
};
static SdsInstructionRule *byte_memory_or_auto_update_operand_rules_table[] CCM1Q_DATA_AT(byte_memory_or_auto_update_operand_rules_table) = {
    &byte_predecrement_indirect_rule,
    &byte_postincrement_indirect_rule,
    &byte_via_memory_rule,
    0
};
static SdsInstructionRule *indirection_or_delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_or_delegate_words_and_pointers_operand_rules_table) = {
    &word_predecrement_indirect_rule,
    &word_postincrement_indirect_rule,
    &word_via_memory_rule,
    0
};
static SdsInstructionRule *word_via_adjacent_long_memory_operand_rules_table[] CCM1Q_DATA_AT(word_via_adjacent_long_memory_operand_rules_table) = {
    &word_via_adjacent_long_memory_rule,
    0
};
static SdsInstructionRule word_memory_or_auto_update_delegate_forms[] CCM1Q_DATA_AT(word_memory_or_auto_update_delegate_forms) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *signed_word_via_word_memory_or_auto_update_operand_rules_table[] CCM1Q_DATA_AT(signed_word_via_word_memory_or_auto_update_operand_rules_table) = {
    &signed_word_via_word_memory_or_auto_update_rule,
    0
};
static SdsInstructionRule *unsigned_word_or_pointer_via_word_memory_or_auto_update_operand_rules_table[] CCM1Q_DATA_AT(unsigned_word_or_pointer_via_word_memory_or_auto_update_operand_rules_table) = {
    &unsigned_word_or_pointer_via_word_memory_or_auto_update_rule,
    0
};
static SdsInstructionRule *long_memory_or_auto_update_operand_rules_table[] CCM1Q_DATA_AT(long_memory_or_auto_update_operand_rules_table) = {
    &long_predecrement_indirect_rule,
    &rule_long_indirection_form,
    &long_via_memory_rule,
    0
};
static SdsInstructionRule *long_via_adjacent_long_memory_operand_rules_table[] CCM1Q_DATA_AT(long_via_adjacent_long_memory_operand_rules_table) = {
    &long_via_adjacent_long_memory_rule,
    0
};
static SdsInstructionRule *delegate_function_operand_rules_table[] CCM1Q_DATA_AT(delegate_function_operand_rules_table) = {
    &rule_operand_delegate_form,
    0
};
static SdsInstructionRule *aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules_table) = {
    &aggregate_or_member_pointer_via_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule *aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules_table) = {
    &aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule *aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules_table) = {
    &aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule *aggregate_or_member_pointer_via_memory_operand_rules_table[] CCM1Q_DATA_AT(aggregate_or_member_pointer_via_memory_operand_rules_table) = {
    &aggregate_or_member_pointer_via_memory_rule,
    0
};
static const void * aggregate_indirection_delegate_choices CCM1Q_DATA_AT(aggregate_indirection_delegate_choices) = aggregate_or_member_pointer_via_adjacent_long_memory_rule;
CCM1Q_ZERO_SPAN(4);
static const void * a6_offset_rule_operand_spelling CCM1Q_DATA_AT(a6_offset_rule_operand_spelling) = aggregate_alternate_indirection_delegate_form_data;
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *bit_field_via_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(bit_field_via_memory_or_pc_relative_operand_rules_table) = {
    &bit_field_via_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule signed_and_unsigned_bit_field_address_forms[] CCM1Q_DATA_AT(signed_and_unsigned_bit_field_address_forms) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         bit_field_via_memory_or_pc_relative_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         bit_field_via_memory_or_pc_relative_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *signed_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(signed_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table) = {
    &signed_bit_field_via_bit_field_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule *unsigned_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(unsigned_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table) = {
    &unsigned_bit_field_via_bit_field_memory_or_pc_relative_rule,
    0
};
static SdsInstructionRule *bit_field_via_memory_operand_rules_table[] CCM1Q_DATA_AT(bit_field_via_memory_operand_rules_table) = {
    &bit_field_via_memory_rule,
    0
};
static SdsInstructionRule *indexed_or_symbol_or_pc_relative_operand_rules_table[] CCM1Q_DATA_AT(indexed_or_symbol_or_pc_relative_operand_rules_table) = {
    &word_or_long_via_absolute_symbol_or_constant_rule,
    &word_or_long_via_indexed_displacement_rule,
    &word_or_long_via_base_displacement_rule,
    &word_or_long_via_pc_relative_symbol_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *long_indexed_or_symbolic_address_rules_table[] CCM1Q_DATA_AT(long_indexed_or_symbolic_address_rules_table) = {
    &long_via_absolute_symbol_or_constant_rule,
    &long_via_indexed_displacement_rule,
    &long_via_base_displacement_rule,
    &long_via_pc_relative_symbol_rule,
    0
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule float_no_value_operand_size_forms[] CCM1Q_DATA_AT(float_no_value_operand_size_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_rules, 0, single_float_operand_size_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_preferred_rules, 0, preferred_single_float_operand_size_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_rules, 0, wide_float_operand_size_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_preferred_rules, 0, preferred_wide_float_operand_size_template),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_rules, 0, float_operand_size_template),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_preferred_rules, 0, preferred_float_operand_size_template),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         integer_no_value_high_priority_rules, 0, high_priority_float_operand_size_template),
};
static SdsInstructionRule *indirection_single_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_single_float_operand_rules_table) = {
    &single_float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule *preferred_single_float_no_value_operand_size_rules_table[] CCM1Q_DATA_AT(preferred_single_float_no_value_operand_size_rules_table) = {
    &preferred_single_float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule *indirection_wide_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_wide_float_operand_rules_table) = {
    &rule_wide_float_indirection_form,
    0
};
static SdsInstructionRule *preferred_wide_float_no_value_operand_size_rules_table[] CCM1Q_DATA_AT(preferred_wide_float_no_value_operand_size_rules_table) = {
    &preferred_wide_float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule *float_no_value_operand_size_rules_table[] CCM1Q_DATA_AT(float_no_value_operand_size_rules_table) = {
    &float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule *indirection_floats_operand_rules_table[] CCM1Q_DATA_AT(indirection_floats_operand_rules_table) = {
    &preferred_float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule *high_priority_float_no_value_operand_size_rules_table[] CCM1Q_DATA_AT(high_priority_float_no_value_operand_size_rules_table) = {
    &high_priority_float_no_value_operand_size_rule,
    0
};
static SdsInstructionRule **integer_temporary_slots[] CCM1Q_DATA_AT(integer_temporary_slots) = {
    compiler_register_integers_and_pointers_operand_rules,
    0,
};
static SdsInstructionRule **wide_integer_temporary_slots[] CCM1Q_DATA_AT(wide_integer_temporary_slots) = {
    compiler_register_word_or_long_integers_and_pointers_operand_rules,
    0,
};
static SdsInstructionRule **integer_pair_temporary_slots[] CCM1Q_DATA_AT(integer_pair_temporary_slots) = {
    compiler_register_integers_and_pointers_operand_rules, compiler_register_word_or_long_integers_and_pointers_operand_rules,
    0,
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule **supplementary_register_temporary_slots[] CCM1Q_DATA_AT(supplementary_register_temporary_slots) = {
    floating_register_operand_rules,
    0,
};
static SdsInstructionRule *count_and_index_scratch_choices[] CCM1Q_DATA_AT(count_and_index_scratch_choices) = {
    &d1_operand_rule, &a0_operand_rule,
    &a1_operand_rule,
    0,
};
static SdsInstructionRule **three_count_and_index_temporary_slots[] CCM1Q_DATA_AT(three_count_and_index_temporary_slots) = {
    (SdsInstructionRule **)count_and_index_scratch_choices_data, (SdsInstructionRule **)count_and_index_scratch_choices_data,
    (SdsInstructionRule **)count_and_index_scratch_choices_data,
    0,
};
static SdsInstructionRule *standalone_index_scratch_choices[] CCM1Q_DATA_AT(standalone_index_scratch_choices) = {
    &a0_operand_rule,
    0,
};
static SdsInstructionRule **index_temporary_slots[] CCM1Q_DATA_AT(index_temporary_slots) = {
    (SdsInstructionRule **)standalone_index_scratch_choices_data,
    0,
};
static SdsInstructionRule *index_and_register_scratch_choices[] CCM1Q_DATA_AT(index_and_register_scratch_choices) = {
    &a0_operand_rule, &a1_operand_rule,
    0,
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule **two_index_temporary_slots[] CCM1Q_DATA_AT(two_index_temporary_slots) = {
    (SdsInstructionRule **)index_and_register_scratch_choices_data, (SdsInstructionRule **)index_and_register_scratch_choices_data,
    0,
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule *preferred_register_scratch_choices[] CCM1Q_DATA_AT(preferred_register_scratch_choices) = {
    &d0_operand_rule, &d1_operand_rule,
    &a0_operand_rule, &a1_operand_rule,
    0,
};
CCM1Q_ZERO_SPAN(4);
static SdsInstructionRule **four_preferred_register_temporary_slots[] CCM1Q_DATA_AT(four_preferred_register_temporary_slots) = {
    (SdsInstructionRule **)preferred_register_scratch_choices_data, (SdsInstructionRule **)preferred_register_scratch_choices_data,
    (SdsInstructionRule **)preferred_register_scratch_choices_data, (SdsInstructionRule **)preferred_register_scratch_choices_data,
    0,
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(symbol_or_constant_words_and_pointers_operand_rules, symbol_or_constant_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(rule_pc_relative_symbol_operand_forms, pc_relative_symbol_operand_forms, 0)
CCM1Q_DATA_ALIAS(pc_relative_symbol_only_operand_rules, pc_relative_symbol_only_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(absolute_or_pc_relative_symbol_operand_rules, operand_symbol_or_pc_relative_symbol_rules, 0)
CCM1Q_DATA_ALIAS(rule_pc_relative_symbol_address_forms, pc_relative_symbol_address_forms, 0)
CCM1Q_DATA_ALIAS(pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(address_register_indirect_rule, indirection_all_matchable_forms, 0)
CCM1Q_DATA_ALIAS(base_displacement_indirect_rule, indirection_all_matchable_forms, 24)
CCM1Q_DATA_ALIAS(suppressed_base_index_indirect_rule, indirection_all_matchable_forms, 48)
CCM1Q_DATA_ALIAS(register_displacement_indirect_rule, indirection_all_matchable_forms, 72)
CCM1Q_DATA_ALIAS(indexed_displacement_indirect_rule, indirection_all_matchable_forms, 96)
CCM1Q_DATA_ALIAS(indexed_displacement_fallback_indirect_rule, indirection_all_matchable_forms, 120)
CCM1Q_DATA_ALIAS(adjacent_long_indexed_indirect_rule, indirection_all_matchable_forms, 144)
CCM1Q_DATA_ALIAS(third_long_indexed_indirect_rule, indirection_all_matchable_forms, 168)
CCM1Q_DATA_ALIAS(adjacent_long_indexed_fallback_indirect_rule, indirection_all_matchable_forms, 192)
CCM1Q_DATA_ALIAS(third_long_indexed_fallback_indirect_rule, indirection_all_matchable_forms, 216)
CCM1Q_DATA_ALIAS(symbol_or_absolute_constant_indirect_rule, indirection_all_matchable_forms, 240)
CCM1Q_DATA_ALIAS(immediate_displacement_indirect_rule, indirection_all_matchable_forms, 264)
CCM1Q_DATA_ALIAS(pc_relative_symbol_indirect_rule, indirection_all_matchable_forms, 288)
CCM1Q_DATA_ALIAS(byte_postincrement_indirect_rule, indirection_all_matchable_forms, 312)
CCM1Q_DATA_ALIAS(word_postincrement_indirect_rule, indirection_all_matchable_forms, 336)
CCM1Q_DATA_ALIAS(rule_long_indirection_form, indirection_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(single_float_postincrement_indirect_rule, indirection_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(wide_float_postincrement_indirect_rule, indirection_supplementary_forms, 48)
CCM1Q_DATA_ALIAS(byte_predecrement_indirect_rule, indirection_byte_integers_forms, 0)
CCM1Q_DATA_ALIAS(word_predecrement_indirect_rule, indirection_byte_integers_forms, 24)
CCM1Q_DATA_ALIAS(long_predecrement_indirect_rule, long_and_float_predecrement_forms, 0)
CCM1Q_DATA_ALIAS(rule_single_float_indirection_form, long_and_float_predecrement_forms, 24)
CCM1Q_DATA_ALIAS(wide_float_predecrement_indirect_rule, long_and_float_predecrement_forms, 48)
CCM1Q_DATA_ALIAS(single_float_d0_indirect_rule, single_float_indirect_register_form, 0)
CCM1Q_DATA_ALIAS(wide_float_indirect_register_form_data, wide_float_indirect_register_form, 0)
CCM1Q_DATA_ALIAS(rule_operand_indirection_form, wide_float_indirect_register_form, 24)
CCM1Q_DATA_ALIAS(function_symbol_indirect_rule, aggregate_and_function_indirection_forms, 24)
CCM1Q_DATA_ALIAS(byte_effective_address_constant_rule, constant_or_delegate_byte_integers_forms, 0)
CCM1Q_DATA_ALIAS(word_displacement_constant_rule, constant_or_delegate_byte_integers_forms, 24)
CCM1Q_DATA_ALIAS(word_immediate_symbol_or_constant_rule, constant_or_delegate_byte_integers_forms, 48)
CCM1Q_DATA_ALIAS(long_effective_address_constant_rule, constant_or_delegate_byte_integers_forms, 72)
CCM1Q_DATA_ALIAS(rule_long_delegate_form, delegate_or_constant_supplementary_forms, 0)
CCM1Q_DATA_ALIAS(single_float_immediate_constant_rule, delegate_or_constant_supplementary_forms, 24)
CCM1Q_DATA_ALIAS(wide_float_immediate_constant_rule, delegate_or_constant_supplementary_forms, 48)
CCM1Q_DATA_ALIAS(word_or_long_via_base_displacement_rule, indexed_and_symbolic_address_delegate_forms, 0)
CCM1Q_DATA_ALIAS(word_or_long_via_indexed_displacement_rule, indexed_and_symbolic_address_delegate_forms, 24)
CCM1Q_DATA_ALIAS(word_or_long_via_absolute_symbol_or_constant_rule, indexed_and_symbolic_address_delegate_forms, 48)
CCM1Q_DATA_ALIAS(word_or_long_via_pc_relative_symbol_rule, indexed_and_symbolic_address_delegate_forms, 72)
CCM1Q_DATA_ALIAS(long_via_base_displacement_rule, indexed_and_symbolic_address_delegate_forms, 96)
CCM1Q_DATA_ALIAS(long_via_indexed_displacement_rule, indexed_and_symbolic_address_delegate_forms, 120)
CCM1Q_DATA_ALIAS(long_via_absolute_symbol_or_constant_rule, indexed_and_symbolic_address_delegate_forms, 144)
CCM1Q_DATA_ALIAS(long_via_pc_relative_symbol_rule, indexed_and_symbolic_address_delegate_forms, 168)
CCM1Q_DATA_ALIAS(constant_byte_integers_operand_rules, constant_byte_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(constant_or_delegate_words_and_pointers_operand_rules, constant_or_delegate_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(constant_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_byte_integers_operand_rules, indirection_byte_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_words_and_pointers_operand_rules, indirection_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_longs_and_pointers_operand_rules, indirection_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(function_address_operand_rules, operand_indirection_rules, 0)
CCM1Q_DATA_ALIAS(indirection_all_matchable_operand_rules, indirection_all_matchable_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjacent_long_indirect_operand_rules, adjacent_long_indirect_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirect_operand_variants_rules, indirect_operand_variants, 0)
CCM1Q_DATA_ALIAS(indirect_or_pc_relative_operand_rules, indirect_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(pc_relative_memory_rule_slot, indirect_or_pc_relative_operand_rules_table, 20)
CCM1Q_DATA_ALIAS(adjacent_long_indirect_or_pc_relative_operand_rules, adjacent_long_indirect_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(adjacent_long_pc_relative_memory_rule_slot, adjacent_long_indirect_or_pc_relative_operand_rules_table, 20)
CCM1Q_DATA_ALIAS(third_long_indirect_or_pc_relative_operand_rules, third_long_indirect_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(immediate_displacement_indirect_operand_rules, immediate_displacement_indirect_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_via_memory_rule, scalar_memory_delegate_forms, 0)
CCM1Q_DATA_ALIAS(word_via_memory_rule, scalar_memory_delegate_forms, 24)
CCM1Q_DATA_ALIAS(word_via_adjacent_long_memory_rule, scalar_memory_delegate_forms, 48)
CCM1Q_DATA_ALIAS(long_via_memory_rule, scalar_memory_delegate_forms, 72)
CCM1Q_DATA_ALIAS(long_via_adjacent_long_memory_rule, long_and_float_memory_delegate_forms, 0)
CCM1Q_DATA_ALIAS(single_float_via_memory_rule, long_and_float_memory_delegate_forms, 24)
CCM1Q_DATA_ALIAS(wide_float_via_adjacent_long_memory_rule, long_and_float_memory_delegate_forms, 48)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_memory_rule, aggregate_memory_delegate_forms, 0)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_adjacent_long_memory_rule, aggregate_indirection_delegate_form, 0)
CCM1Q_DATA_ALIAS(aggregate_alternate_indirection_delegate_form_data, aggregate_alternate_indirection_delegate_form, 0)
CCM1Q_DATA_ALIAS(bit_field_via_memory_rule, bit_field_memory_delegate_form, 0)
CCM1Q_DATA_ALIAS(byte_via_memory_or_pc_relative_rule, scalar_memory_or_pc_relative_delegate_forms, 0)
CCM1Q_DATA_ALIAS(word_via_memory_or_pc_relative_rule, scalar_memory_or_pc_relative_delegate_forms, 24)
CCM1Q_DATA_ALIAS(long_via_memory_or_pc_relative_rule, long_memory_or_pc_relative_delegate_form, 0)
CCM1Q_DATA_ALIAS(rule_single_float_delegate_form, unsigned_long_indirection_delegate_form, 24)
CCM1Q_DATA_ALIAS(rule_wide_float_delegate_form, aggregate_and_bit_field_address_delegate_forms, 24)
CCM1Q_DATA_ALIAS(rule_operand_delegate_form, aggregate_and_bit_field_address_delegate_forms, 48)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_memory_or_pc_relative_rule, aggregate_and_bit_field_address_delegate_forms, 72)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_rule, aggregate_and_bit_field_address_delegate_forms, 96)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_rule, aggregate_and_bit_field_address_delegate_forms, 120)
CCM1Q_DATA_ALIAS(bit_field_via_memory_or_pc_relative_rule, aggregate_and_bit_field_address_delegate_forms, 144)
CCM1Q_DATA_ALIAS(operand_byte_integers_operand_rules, operand_byte_integers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(operand_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(operand_longs_and_pointers_operand_rules, operand_longs_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_or_delegate_single_float_operand_rules, indirection_or_delegate_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_single_float_operand_rules, delegate_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_float_push_source_rules, wide_float_push_source_rules_table, 0)
CCM1Q_DATA_ALIAS(single_float_source_operand_rules, single_float_source_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(wide_float_source_operand_rules, wide_float_source_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(single_float_fmove_store_operand_rules, single_float_fmove_store_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(double_fmove_store_operand_rules, double_fmove_store_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_via_byte_operand_rule, delegate_unsigned_byte_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_operand_rule, delegate_unsigned_byte_forms, 24)
CCM1Q_DATA_ALIAS(unsigned_byte_via_byte_operand_rules, unsigned_byte_via_byte_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_operand_rules, unsigned_word_or_pointer_via_word_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_logical_operand_rules, byte_logical_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_byte_via_byte_logical_operand_rule, delegate_signed_byte_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_via_byte_logical_operand_rule, delegate_signed_byte_forms, 24)
CCM1Q_DATA_ALIAS(signed_byte_via_byte_logical_operand_rules, signed_byte_via_byte_logical_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_byte_via_byte_logical_operand_rules, unsigned_byte_via_byte_logical_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_data_operand_rules, word_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_via_word_data_operand_rule, delegate_signed_word_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_data_operand_rule, delegate_signed_word_forms, 24)
CCM1Q_DATA_ALIAS(signed_word_via_word_data_operand_rules, signed_word_via_word_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_data_operand_rules, unsigned_word_or_pointer_via_word_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_data_operand_rules, long_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_via_long_data_operand_rule, signed_long_data_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_long_data_operand_rule, unsigned_long_data_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(signed_long_via_long_data_operand_rules, signed_long_via_long_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_long_or_pointer_via_long_data_operand_rules, unsigned_long_or_pointer_via_long_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(compiler_indirection_or_delegate_byte_integers_operand_rules, indirection_operand_supplementary_table, 0)
CCM1Q_DATA_ALIAS(indirection_operand_supplementary_table_word_6_data, indirection_operand_supplementary_table, 24)
CCM1Q_DATA_ALIAS(unsigned_byte_operand_delegate_form_data, unsigned_byte_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(signed_word_delegate_operand_choices_rules, signed_word_delegate_operand_choices, 0)
CCM1Q_DATA_ALIAS(word_alterable_data_operand_rules, word_alterable_data_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_operand_delegate_form_data, signed_word_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(unsigned_word_operand_delegate_form_data, unsigned_word_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(unsigned_word_delegate_operand_choices_rules, unsigned_word_delegate_operand_choices, 0)
CCM1Q_DATA_ALIAS(compiler_indirection_or_delegate_longs_and_pointers_operand_rules, alternate_indirect_long_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_long_indirect_destination_rule, signed_long_indirect_destination_form, 0)
CCM1Q_DATA_ALIAS(unsigned_long_indirect_destination_rule, unsigned_long_operand_delegate_form, 0)
CCM1Q_DATA_ALIAS(signed_long_indirect_destination_rules, signed_long_indirect_destination_rules_table, 0)
CCM1Q_DATA_ALIAS(single_float_move_destination_rules, operand_indirection_or_delegate_rules, 0)
CCM1Q_DATA_ALIAS(wide_float_via_adjacent_long_memory_operand_rules, wide_float_via_adjacent_long_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(byte_memory_or_auto_update_operand_rules, byte_memory_or_auto_update_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_or_delegate_words_and_pointers_operand_rules, indirection_or_delegate_words_and_pointers_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_via_adjacent_long_memory_operand_rules, word_via_adjacent_long_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_word_via_word_memory_or_auto_update_rule, word_memory_or_auto_update_delegate_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_memory_or_auto_update_rule, word_memory_or_auto_update_delegate_forms, 24)
CCM1Q_DATA_ALIAS(signed_word_via_word_memory_or_auto_update_operand_rules, signed_word_via_word_memory_or_auto_update_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_word_or_pointer_via_word_memory_or_auto_update_operand_rules, unsigned_word_or_pointer_via_word_memory_or_auto_update_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_memory_or_auto_update_operand_rules, long_memory_or_auto_update_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(long_via_adjacent_long_memory_operand_rules, long_via_adjacent_long_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(delegate_function_operand_rules, delegate_function_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules, aggregate_or_member_pointer_via_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules, aggregate_or_member_pointer_via_adjacent_long_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules, aggregate_or_member_pointer_via_third_long_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(aggregate_or_member_pointer_via_memory_operand_rules, aggregate_or_member_pointer_via_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(bit_field_via_memory_or_pc_relative_operand_rules, bit_field_via_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(signed_bit_field_via_bit_field_memory_or_pc_relative_rule, signed_and_unsigned_bit_field_address_forms, 0)
CCM1Q_DATA_ALIAS(unsigned_bit_field_via_bit_field_memory_or_pc_relative_rule, signed_and_unsigned_bit_field_address_forms, 24)
CCM1Q_DATA_ALIAS(signed_bit_field_via_bit_field_memory_or_pc_relative_operand_rules, signed_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(unsigned_bit_field_via_bit_field_memory_or_pc_relative_operand_rules, unsigned_bit_field_via_bit_field_memory_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(bit_field_via_memory_operand_rules, bit_field_via_memory_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(indexed_or_symbol_or_pc_relative_operand_rules, indexed_or_symbol_or_pc_relative_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(word_or_long_pc_relative_value_rule_slot, indexed_or_symbol_or_pc_relative_operand_rules_table, 12)
CCM1Q_DATA_ALIAS(long_indexed_or_symbolic_address_rules, long_indexed_or_symbolic_address_rules_table, 0)
CCM1Q_DATA_ALIAS(long_pc_relative_value_rule_slot, long_indexed_or_symbolic_address_rules_table, 12)
CCM1Q_DATA_ALIAS(single_float_no_value_operand_size_rule, float_no_value_operand_size_forms, 0)
CCM1Q_DATA_ALIAS(preferred_single_float_no_value_operand_size_rule, float_no_value_operand_size_forms, 24)
CCM1Q_DATA_ALIAS(rule_wide_float_indirection_form, float_no_value_operand_size_forms, 48)
CCM1Q_DATA_ALIAS(preferred_wide_float_no_value_operand_size_rule, float_no_value_operand_size_forms, 72)
CCM1Q_DATA_ALIAS(float_no_value_operand_size_rule, float_no_value_operand_size_forms, 96)
CCM1Q_DATA_ALIAS(preferred_float_no_value_operand_size_rule, float_no_value_operand_size_forms, 120)
CCM1Q_DATA_ALIAS(high_priority_float_no_value_operand_size_rule, float_no_value_operand_size_forms, 144)
CCM1Q_DATA_ALIAS(indirection_single_float_operand_rules, indirection_single_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(preferred_single_float_no_value_operand_size_rules, preferred_single_float_no_value_operand_size_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_wide_float_operand_rules, indirection_wide_float_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(preferred_wide_float_no_value_operand_size_rules, preferred_wide_float_no_value_operand_size_rules_table, 0)
CCM1Q_DATA_ALIAS(float_no_value_operand_size_rules, float_no_value_operand_size_rules_table, 0)
CCM1Q_DATA_ALIAS(indirection_floats_operand_rules, indirection_floats_operand_rules_table, 0)
CCM1Q_DATA_ALIAS(high_priority_float_no_value_operand_size_rules, high_priority_float_no_value_operand_size_rules_table, 0)
CCM1Q_DATA_ALIAS(integer_temporary_slots, integer_temporary_slots, 0)
CCM1Q_DATA_ALIAS(wide_integer_temporary_slots, wide_integer_temporary_slots, 0)
CCM1Q_DATA_ALIAS(integer_pair_temporary_slots, integer_pair_temporary_slots, 0)
CCM1Q_DATA_ALIAS(supplementary_register_temporary_slots, supplementary_register_temporary_slots, 0)
CCM1Q_DATA_ALIAS(count_and_index_scratch_choices_data, count_and_index_scratch_choices, 0)
CCM1Q_DATA_ALIAS(three_count_and_index_temporary_slots, three_count_and_index_temporary_slots, 0)
CCM1Q_DATA_ALIAS(standalone_index_scratch_choices_data, standalone_index_scratch_choices, 0)
CCM1Q_DATA_ALIAS(index_temporary_slots, index_temporary_slots, 0)
CCM1Q_DATA_ALIAS(index_and_register_scratch_choices_data, index_and_register_scratch_choices, 0)
CCM1Q_DATA_ALIAS(two_index_temporary_slots, two_index_temporary_slots, 0)
CCM1Q_DATA_ALIAS(preferred_register_scratch_choices_data, preferred_register_scratch_choices, 0)
CCM1Q_DATA_ALIAS(four_preferred_register_temporary_slots, four_preferred_register_temporary_slots, 0)
