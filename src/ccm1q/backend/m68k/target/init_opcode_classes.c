#include "compiler_abi.h"
#include "instruction_rules.h"

typedef struct OpcodeTraits {
    unsigned char opcode;
    unsigned char flags;
    unsigned short supported_register_operation;
} OpcodeTraits;

static const OpcodeTraits opcode_traits[] = {
    { EXPR_NEGATE_IN_PLACE, EXPR_CLASS_OPERAND_EFFECT, M68K_REGISTER_NEGATE_IN_PLACE },
    { EXPR_COMPLEMENT_IN_PLACE, EXPR_CLASS_OPERAND_EFFECT, M68K_REGISTER_COMPLEMENT_IN_PLACE },
    { EXPR_EXTEND_IN_PLACE, EXPR_CLASS_OPERAND_EFFECT, M68K_REGISTER_EXTEND_IN_PLACE },
    { EXPR_CALL_NO_ARGUMENTS, EXPR_CLASS_CALL, 0 },
    { EXPR_CALL_WITH_ARGUMENTS, EXPR_CLASS_CALL, 0 },
    { EXPR_ASSIGN, EXPR_CLASS_ASSIGNMENT, 0 },
    { EXPR_ADD_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_ADD_ASSIGN },
    { EXPR_SUBTRACT_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_SUBTRACT_ASSIGN },
    { EXPR_MULTIPLY_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_MULTIPLY_ASSIGN },
    { EXPR_DIVIDE_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_DIVIDE_ASSIGN },
    { EXPR_REMAINDER_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_REMAINDER_ASSIGN },
    { EXPR_BIT_FIELD_TEST, EXPR_CLASS_OPERAND_EFFECT, M68K_REGISTER_BIT_FIELD_TEST },
    { EXPR_CALL_WITH_RESULT_ADDRESS, EXPR_CLASS_CALL, 0 },
    { EXPR_SHIFT_RIGHT_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_SHIFT_RIGHT_ASSIGN },
    { EXPR_SHIFT_LEFT_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_SHIFT_LEFT_ASSIGN },
    { EXPR_AND_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_AND_ASSIGN },
    { EXPR_XOR_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_XOR_ASSIGN },
    { EXPR_OR_ASSIGN, EXPR_CLASS_ASSIGNMENT, M68K_REGISTER_OR_ASSIGN },
    { EXPR_EQUAL, EXPR_CLASS_COMPARISON, 0 },
    { EXPR_NOT_EQUAL, EXPR_CLASS_COMPARISON, 0 },
    { EXPR_LESS, EXPR_CLASS_COMPARISON, 0 },
    { EXPR_GREATER, EXPR_CLASS_COMPARISON, 0 },
    { EXPR_LESS_EQUAL, EXPR_CLASS_COMPARISON, 0 },
    { EXPR_GREATER_EQUAL, EXPR_CLASS_COMPARISON, 0 },
};

int init_opcode_classes(void)
{
    unsigned int opcode;
    unsigned int entry;

    for (opcode = 0; opcode < EXPRESSION_OPCODE_COUNT; ++opcode) {
        backend_opcode_class_flags[opcode] = 0;
        backend_opcode_register_classes[opcode] = 0;
    }
    for (opcode = 1; opcode < EXPR_NEGATE; ++opcode)
        backend_opcode_class_flags[opcode] = EXPR_CLASS_LEAF;
    for (opcode = EXPR_NEGATE; opcode < EXPR_CALL_WITH_ARGUMENTS; ++opcode)
        backend_opcode_class_flags[opcode] = EXPR_CLASS_UNARY;
    for (opcode = EXPR_CALL_WITH_ARGUMENTS; opcode < EXPR_CONDITIONAL; ++opcode)
        backend_opcode_class_flags[opcode] = EXPR_CLASS_BINARY;

    for (entry = 0; entry < sizeof opcode_traits / sizeof opcode_traits[0]; ++entry) {
        const OpcodeTraits *traits = &opcode_traits[entry];
        backend_opcode_class_flags[traits->opcode] |= traits->flags;
        backend_opcode_register_classes[traits->opcode] = traits->supported_register_operation;
    }
    return (unsigned char)backend_opcode_class_flags[EXPR_EXTEND_IN_PLACE];
}
