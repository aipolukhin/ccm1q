#include "compiler_abi.h"
#include "instruction_rules.h"

extern SdsInstructionRule *negate_rules[];
extern SdsInstructionRule *complement_rules[];
extern SdsInstructionRule *convert_expression_rules[];
extern SdsInstructionRule *neg_in_place_rules[];
extern SdsInstructionRule *complement_in_place_rules[];
extern SdsInstructionRule *extend_in_place_rules[];
extern SdsInstructionRule *call_without_arguments_rules[];
extern SdsInstructionRule *push_rules[];
extern SdsInstructionRule *test_rules[];
extern SdsInstructionRule *assign_rules[];
extern SdsInstructionRule *add_assign_rules[];
extern SdsInstructionRule *sub_assign_rules[];
extern SdsInstructionRule *mul_assign_rules[];
extern SdsInstructionRule *div_assign_rules[];
extern SdsInstructionRule *remainder_assign_rules[];
extern SdsInstructionRule *bit_field_extract_rules[];
extern SdsInstructionRule *bit_field_test_rules[];
extern SdsInstructionRule *call_with_result_address_rules[];
extern SdsInstructionRule *comparison_rules[];
extern SdsInstructionRule *register_comparison_rules[];
extern SdsInstructionRule *test_bit_rules[];
extern SdsInstructionRule *shift_right_assign_rules[];
extern SdsInstructionRule *shift_left_assign_rules[];
extern SdsInstructionRule *and_assign_rules[];
extern SdsInstructionRule *xor_assign_rules[];
extern SdsInstructionRule *or_assign_rules[];
extern SdsInstructionRule *addition_rules[];
extern SdsInstructionRule *subtraction_rules[];
extern SdsInstructionRule *multiplication_rules[];
extern SdsInstructionRule *division_rules[];
extern SdsInstructionRule *mul_bytes_rules[];
extern SdsInstructionRule *mul_words_rules[];
extern SdsInstructionRule *remainder_rules[];
extern SdsInstructionRule *shift_right_rules[];
extern SdsInstructionRule *shift_left_rules[];
extern SdsInstructionRule *bitwise_and_rules[];
extern SdsInstructionRule *bitwise_xor_rules[];
extern SdsInstructionRule *bitwise_or_rules[];

static SdsInstructionRule **const default_parent_rules[EXPRESSION_OPCODE_COUNT] = {
    [EXPR_NEGATE] = negate_rules,
    [EXPR_COMPLEMENT] = complement_rules,
    [EXPR_CONVERT] = convert_expression_rules,
    [EXPR_NEGATE_IN_PLACE] = neg_in_place_rules,
    [EXPR_COMPLEMENT_IN_PLACE] = complement_in_place_rules,
    [EXPR_EXTEND_IN_PLACE] = extend_in_place_rules,
    [EXPR_CALL_NO_ARGUMENTS] = call_without_arguments_rules,
    [EXPR_PUSH_ARGUMENT] = push_rules,
    [EXPR_TEST_VALUE] = test_rules,
    [EXPR_ASSIGN] = assign_rules,
    [EXPR_ADD_ASSIGN] = add_assign_rules,
    [EXPR_SUBTRACT_ASSIGN] = sub_assign_rules,
    [EXPR_MULTIPLY_ASSIGN] = mul_assign_rules,
    [EXPR_DIVIDE_ASSIGN] = div_assign_rules,
    [EXPR_REMAINDER_ASSIGN] = remainder_assign_rules,
    [EXPR_BIT_FIELD_EXTRACT] = bit_field_extract_rules,
    [EXPR_BIT_FIELD_TEST] = bit_field_test_rules,
    [EXPR_CALL_WITH_RESULT_ADDRESS] = call_with_result_address_rules,
    [EXPR_COMPARE] = comparison_rules,
    [EXPR_COMPARE_REGISTER] = register_comparison_rules,
    [EXPR_TEST_BIT] = test_bit_rules,
    [EXPR_SHIFT_RIGHT_ASSIGN] = shift_right_assign_rules,
    [EXPR_SHIFT_LEFT_ASSIGN] = shift_left_assign_rules,
    [EXPR_AND_ASSIGN] = and_assign_rules,
    [EXPR_XOR_ASSIGN] = xor_assign_rules,
    [EXPR_OR_ASSIGN] = or_assign_rules,
    [EXPR_ADD] = addition_rules,
    [EXPR_SUBTRACT] = subtraction_rules,
    [EXPR_MULTIPLY] = multiplication_rules,
    [EXPR_DIVIDE] = division_rules,
    [EXPR_MULTIPLY_BYTES] = mul_bytes_rules,
    [EXPR_MULTIPLY_WORDS] = mul_words_rules,
    [EXPR_REMAINDER] = remainder_rules,
    [EXPR_SHIFT_RIGHT] = shift_right_rules,
    [EXPR_SHIFT_LEFT] = shift_left_rules,
    [EXPR_BITWISE_AND] = bitwise_and_rules,
    [EXPR_BITWISE_XOR] = bitwise_xor_rules,
    [EXPR_BITWISE_OR] = bitwise_or_rules,
};

SdsInstructionRule **init_parent_rule_tables(void)
{
    unsigned int opcode;

    for (opcode = 0; opcode < EXPRESSION_OPCODE_COUNT; ++opcode) {
        SdsInstructionRule **rules = default_parent_rules[opcode];
        backend_parent_rules_by_opcode[opcode] = rules && rules[0] ? rules : 0;
    }
    /* The driver initializer returns the last table index in a pointer-sized result. */
    return (SdsInstructionRule **)(EXPRESSION_OPCODE_COUNT - 1);
}
