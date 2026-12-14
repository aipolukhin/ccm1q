/* Fold the unary operand into a binary or conditional expression
 * according to token precedence and the current C or C++ dialect. */
#include "compiler_records.h"
#include "expression_operands.h"
#include "compiler_operators.h"
#include "options_file.h"

typedef struct SdsExpression SdsExpression;

SdsExpression *parse_unary(int parse_flags, ccm1q_u8 *pending_indirection);
SdsExpression *parse_nested(int minimum_precedence, int parse_flags);
SdsExpression *apply_pending_indirection(SdsExpression *node, ccm1q_u8 *pending_indirection);
SdsExpression *make_conditional(SdsExpression *first, SdsExpression *second, SdsExpression *third);
SdsExpression *make_member_access(SdsExpression *object, SdsExpression *member_pointer, int through_pointer);
unsigned int filter_operator_token(int minimum_precedence);
int next_token(void);
int unget_token(void);
int cxx_resolve_binary_operator(int, SdsExpression **, unsigned char *, SdsExpression **);
void cxx_convert_condition(SdsExpression **, char);
int expect_token(int token);

extern ccm1q_u8 no_effect_reported;
extern ccm1q_u32 cxx_nested_expression_depth;

SdsExpression *parse_operator(
    int minimum_precedence, int parse_flags, ccm1q_u8 *pending_indirection);
SdsExpression *parse_operator(
    int minimum_precedence, int parse_flags, ccm1q_u8 *pending_indirection)
{
    SdsExpression *left;
    SdsExpression *right;
    SdsExpression *middle;
    SdsExpression *converted;
    unsigned int token;
    int precedence;
    int node_opcode;
    int child_flags;
    int selected_opcode;

    child_flags = parse_flags & 4;
    left = parse_unary(parse_flags, pending_indirection);

    for (;;) {
        token = filter_operator_token(minimum_precedence);
        if (token != TOKEN_NONE) {
            precedence = operator_rules[token].precedence;
            node_opcode = operator_rules[token].expression_opcode;

            if (precedence == PREC_ASSIGNMENT) {
                if (minimum_precedence > PREC_ASSIGNMENT)
                    break;
                no_effect_reported = 1;
                right = parse_nested(precedence, child_flags);
                if (!compiler_options.dialect ||
                    !cxx_resolve_binary_operator((int)token, (SdsExpression **)&left, pending_indirection, (SdsExpression **)&right)) {
                    converted = apply_pending_indirection(left, pending_indirection);
                    left = make_assignment(node_opcode, converted, right);
                }
            } else {
                if (precedence <= minimum_precedence)
                    break;

                if (token == TOKEN_LOGICAL_AND || token == TOKEN_LOGICAL_OR)
                    ++cxx_nested_expression_depth;
                right = parse_nested(precedence, child_flags);
                if (token == TOKEN_LOGICAL_AND || token == TOKEN_LOGICAL_OR)
                    --cxx_nested_expression_depth;

                if (compiler_options.dialect &&
                    !(token == TOKEN_COMMA && (parse_flags & 2)) &&
                    token != TOKEN_DOT_STAR &&
                    cxx_resolve_binary_operator((int)token, (SdsExpression **)&left, pending_indirection, (SdsExpression **)&right))
                    continue;

                left = apply_pending_indirection(left, pending_indirection);
                if (token == TOKEN_LOGICAL_OR) {
                    converted = make_logical_not(right);
                    converted = make_logical_not(converted);
                    middle = make_int_constant(1);
                    left = make_conditional(left, middle, converted);
                } else if (token == TOKEN_LOGICAL_AND) {
                    middle = make_int_constant(0);
                    converted = make_logical_not(right);
                    converted = make_logical_not(converted);
                    left = make_conditional(left, converted, middle);
                } else if (token == TOKEN_DOT_STAR || token == TOKEN_ARROW_STAR) {
                    left = (SdsExpression *)make_member_access((SdsExpression *)left, (SdsExpression *)right, token == TOKEN_ARROW_STAR);
                } else {
                    selected_opcode = node_opcode;
                    if (token == TOKEN_COMMA && (parse_flags & 2))
                        selected_opcode = EXPR_COMMA_KEEP_OPERANDS;
                    left = make_binary_expression(selected_opcode, left, right);
                }
            }
            continue;
        }

        /* The conditional operator reads its two arms separately. */
        if (next_token() != TOKEN_QUESTION)
            break;
        if (minimum_precedence > PREC_CONDITIONAL)
            break;
        ++cxx_nested_expression_depth;
        right = parse_nested(0, child_flags);
        expect_token(TOKEN_COLON);
        middle = parse_nested(PREC_CONDITIONAL, child_flags);
        --cxx_nested_expression_depth;
        left = apply_pending_indirection(left, pending_indirection);
        if (compiler_options.dialect)
            cxx_convert_condition((SdsExpression **)&left, 0);
        left = make_conditional(left, right, middle);
    }

    unget_token();
    return left;
}
