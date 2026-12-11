/* 00440cf0. Fold the unary operand into a binary or conditional expression
 * according to token precedence and the current C or C++ dialect. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

typedef struct SdsNodeCandidate SdsNodeCandidate;

/* The scanner returns SDS token numbers. For example, 3 denotes the plus operator. */
extern ccm1q_node_candidate *__cdecl parse_unary(int parse_flags, ccm1q_u8 *pending_indirection) CCM1Q_ELF_LABEL(FUN_00440648);
extern ccm1q_node_candidate *__cdecl parse_nested(int minimum_priority, int parse_flags) CCM1Q_ELF_LABEL(FUN_00440ca1);
extern ccm1q_node_candidate *__cdecl apply_pending_indirection(ccm1q_node_candidate *node, ccm1q_u8 *pending_indirection) CCM1Q_ELF_LABEL(FUN_004405c0);
extern ccm1q_node_candidate *__cdecl make_assignment(int opcode, ccm1q_node_candidate *left, ccm1q_node_candidate *right) CCM1Q_ELF_LABEL(FUN_0040f033);
extern ccm1q_node_candidate *__cdecl ccm1q_node_construct(int opcode, ccm1q_node_candidate *left, ccm1q_node_candidate *right) CCM1Q_ELF_LABEL(FUN_0040e67a);
extern ccm1q_node_candidate *__cdecl make_conditional(ccm1q_node_candidate *first, ccm1q_node_candidate *second, ccm1q_node_candidate *third) CCM1Q_ELF_LABEL(FUN_004101bc);
extern ccm1q_node_candidate *__cdecl make_logical_not(ccm1q_node_candidate *node) CCM1Q_ELF_LABEL(FUN_0048b62d);
extern ccm1q_node_candidate *__cdecl make_int_constant(int value) CCM1Q_ELF_LABEL(FUN_0045535c);
extern SdsNodeCandidate *__cdecl make_member_access(SdsNodeCandidate *object, SdsNodeCandidate *member_pointer, int through_pointer) __asm__("FUN_0045d3cd");
extern unsigned int __cdecl filter_operator_token(int minimum_priority) CCM1Q_ELF_LABEL(FUN_0044104c);
extern int __cdecl next_token(void) CCM1Q_ELF_LABEL(FUN_0041a750);
extern int __cdecl unget_token(void) CCM1Q_ELF_LABEL(FUN_0041a869);
extern int __cdecl cxx_resolve_binary_operator(int, SdsNodeCandidate **, unsigned char *, SdsNodeCandidate **) __asm__("FUN_0046468b");
extern void __cdecl cxx_convert_condition(SdsNodeCandidate **, char) __asm__("FUN_004643d3");
extern int __cdecl expect_token(int token) CCM1Q_ELF_LABEL(FUN_0045519a);

/* Each token has a signed precedence byte and a signed node opcode byte. */
extern const ccm1q_i8 operator_table[] CCM1Q_ELF_LABEL(DAT_004a6750);
extern ccm1q_i8 opt_50_dialect CCM1Q_ELF_LABEL(DAT_004be690);
extern ccm1q_u8 no_effect_reported CCM1Q_ELF_LABEL(DAT_004bd6c1);
extern ccm1q_u32 cxx_nested_expression_depth CCM1Q_ELF_LABEL(DAT_004bd6e8);

enum {
    TOKEN_NESTING_A = 37,
    TOKEN_NESTING_B = 38,
    TOKEN_TERNARY_PREFIX = 42,
    TOKEN_COMMA = 44,
    TOKEN_SPECIAL_A = 51,
    TOKEN_SPECIAL_B = 52
};

ccm1q_node_candidate *__cdecl parse_operator(
    int minimum_priority, int parse_flags, ccm1q_u8 *pending_indirection) CCM1Q_ELF_LABEL(FUN_00440cf0);
ccm1q_node_candidate *__cdecl parse_operator(
    int minimum_priority, int parse_flags, ccm1q_u8 *pending_indirection)
{
    ccm1q_node_candidate *left;
    ccm1q_node_candidate *right;
    ccm1q_node_candidate *middle;
    ccm1q_node_candidate *converted;
    unsigned int token;
    int priority;
    int node_opcode;
    int child_flags;
    int selected_opcode;

    child_flags = parse_flags & 4;
    left = parse_unary(parse_flags, pending_indirection);

    for (;;) {
        token = filter_operator_token(minimum_priority);
        if (token != 0) {
            priority = operator_table[2 * token];
            node_opcode = operator_table[2 * token + 1];

            if (priority == 2) {
                /* 0x440d54..0x440dd2: a separate precedence path. */
                if (minimum_priority > 2)
                    break;
                no_effect_reported = 1;
                right = parse_nested(priority, child_flags);
                if (!opt_50_dialect ||
                    !cxx_resolve_binary_operator((int)token, (SdsNodeCandidate **)&left, pending_indirection, (SdsNodeCandidate **)&right)) {
                    converted = apply_pending_indirection(left, pending_indirection);
                    left = make_assignment(node_opcode, converted, right);
                }
            } else {
                /* 0x440dd7..0x440de8: regular operator acceptance. */
                if (priority <= minimum_priority)
                    break;

                if (token == TOKEN_NESTING_A || token == TOKEN_NESTING_B)
                    ++cxx_nested_expression_depth;
                right = parse_nested(priority, child_flags);
                if (token == TOKEN_NESTING_A || token == TOKEN_NESTING_B)
                    --cxx_nested_expression_depth;

                if (opt_50_dialect &&
                    !(token == TOKEN_COMMA && (parse_flags & 2)) &&
                    token != TOKEN_SPECIAL_A &&
                    cxx_resolve_binary_operator((int)token, (SdsNodeCandidate **)&left, pending_indirection, (SdsNodeCandidate **)&right))
                    continue;

                left = apply_pending_indirection(left, pending_indirection);
                if (token == TOKEN_NESTING_B) {
                    converted = make_logical_not(right);
                    converted = make_logical_not(converted);
                    middle = make_int_constant(1);
                    left = make_conditional(left, middle, converted);
                } else if (token == TOKEN_NESTING_A) {
                    middle = make_int_constant(0);
                    converted = make_logical_not(right);
                    converted = make_logical_not(converted);
                    left = make_conditional(left, converted, middle);
                } else if (token == TOKEN_SPECIAL_A || token == TOKEN_SPECIAL_B) {
                    left = (ccm1q_node_candidate *)make_member_access((SdsNodeCandidate *)left, (SdsNodeCandidate *)right, token == TOKEN_SPECIAL_B);
                } else {
                    selected_opcode = node_opcode;
                    if (token == TOKEN_COMMA && (parse_flags & 2))
                        selected_opcode = 50;
                    left = ccm1q_node_construct(selected_opcode, left, right);
                }
            }
            continue;
        }

        /* 0x440f8e..0x441035: token 42 is handled even after the
         * table-filtered getter rejected it. Preserve the second read. */
        if (next_token() != TOKEN_TERNARY_PREFIX)
            break; /* 0x440faf -> 0x44103a: push this token back */
        if (minimum_priority > 4)
            break;
        ++cxx_nested_expression_depth;
        right = parse_nested(0, child_flags);
        expect_token(43);
        middle = parse_nested(4, child_flags);
        --cxx_nested_expression_depth;
        left = apply_pending_indirection(left, pending_indirection);
        if (opt_50_dialect)
            cxx_convert_condition((SdsNodeCandidate **)&left, 0);
        left = make_conditional(left, right, middle);
    }

    unget_token(); /* scanner pushback at 0x44103a */
    return left;
}
