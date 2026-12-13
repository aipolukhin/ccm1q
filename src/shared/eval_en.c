#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "expression_evaluation.h"

int fold_constant_node(const SdsExpression *node);
int header_is_void(unsigned char *header_bytes);
int derivation_has_kind8(SdsTypeHeader *type_header);
extern char no_pointer_scaling;
SdsExpression *make_assignment(int opcode, SdsExpression *left, SdsExpression *right);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int is_reference_expression(int);
SdsExpression *make_conditional(unsigned char *, SdsExpression *, SdsExpression *);
SdsExpression *make_binary_expression(int opcode, SdsExpression *left, SdsExpression *right);
SdsExpression *make_comparison_expression(int opcode, SdsExpression *left, SdsExpression *right);
int ccm_template_error(char *message);
extern char str_eval_en_unknown_binary_op[];
SdsExpression *make_negate(SdsExpression *node);
SdsExpression *make_complement(SdsExpression *node);
int make_logical_not(unsigned char *operand);
extern char str_eval_en_unknown_unary_op[];

int eval_en(SdsExpression *tree)
{
  if ( !tree )
    return 0;

  unsigned int opcode = tree->opcode;
  unsigned int opcode_class = backend_opcode_class_flags[opcode];
  if ( opcode_class & EXPR_CLASS_LEAF )
    return fold_constant_node(tree);

  SdsTypeHeader result_type = tree->type_header;
  int result_is_void = header_is_void((unsigned char *)&result_type);
  if ( compiler_options.dialect && derivation_has_kind8(&result_type) )
    return 0;

  SdsExpression *rebuilt;
  if ( (opcode_class & EXPR_CLASS_UNARY) && !(opcode_class & EXPR_CLASS_CHANGES_OPERAND) )
  {
    SdsExpression *operand = (SdsExpression *)tree->value_or_left;
    if ( !eval_en(operand) || result_is_void )
      return 0;
    switch ( opcode )
    {
      case EXPR_NEGATE:
        rebuilt = make_negate(operand);
        break;
      case EXPR_COMPLEMENT:
        rebuilt = make_complement(operand);
        break;
      case EXPR_LOGICAL_NOT:
        if ( !tree->flags_or_third )
          operand = (SdsExpression *)make_logical_not((unsigned char *)operand);
        rebuilt = (SdsExpression *)make_logical_not((unsigned char *)operand);
        break;
      case EXPR_CONVERT:
        rebuilt = operand;
        break;
      case EXPR_INDIRECTION:
      case EXPR_NEGATE_IN_PLACE:
      case EXPR_COMPLEMENT_IN_PLACE:
      case EXPR_EXTEND_IN_PLACE:
      case EXPR_CALL_NO_ARGUMENTS:
      case EXPR_INLINE_CALL_RESULT:
      case EXPR_PUSH_ARGUMENT:
      case EXPR_TEST_VALUE:
      case 40:
        return 0;
      default:
        ccm_template_error(str_eval_en_unknown_unary_op);
        return 0;
    }
  }
  else if ( (opcode_class & EXPR_CLASS_BINARY) && !(opcode_class & EXPR_CLASS_CHANGES_OPERAND) )
  {
    SdsExpression *left = (SdsExpression *)tree->value_or_left;
    SdsExpression *right = (SdsExpression *)tree->high_word_or_right;
    int left_constant = eval_en(left);
    int right_constant = eval_en(right);
    if ( (!left_constant && !right_constant) || (opcode != EXPR_COMMA && result_is_void) )
      return 0;
    switch ( opcode )
    {
      case EXPR_COMMA:
      case EXPR_ADD:
      case EXPR_SUBTRACT:
      case EXPR_MULTIPLY:
      case EXPR_DIVIDE:
      case EXPR_REMAINDER:
      case EXPR_SHIFT_RIGHT:
      case EXPR_SHIFT_LEFT:
      case EXPR_BITWISE_AND:
      case EXPR_BITWISE_XOR:
      case EXPR_BITWISE_OR:
        no_pointer_scaling = 1;
        rebuilt = make_binary_expression(opcode, left, right);
        no_pointer_scaling = 0;
        break;
      case EXPR_EQUAL:
      case EXPR_NOT_EQUAL:
      case EXPR_LESS:
      case EXPR_GREATER:
      case EXPR_LESS_EQUAL:
      case EXPR_GREATER_EQUAL:
        rebuilt = make_comparison_expression(opcode, left, right);
        break;
      case EXPR_CALL_WITH_ARGUMENTS:
      case EXPR_COMMA_KEEP_OPERANDS:
      case EXPR_ASSIGN:
      case EXPR_ADD_ASSIGN:
      case EXPR_SUBTRACT_ASSIGN:
      case EXPR_MULTIPLY_ASSIGN:
      case EXPR_DIVIDE_ASSIGN:
      case EXPR_REMAINDER_ASSIGN:
      case EXPR_BIT_FIELD_EXTRACT:
      case EXPR_BIT_FIELD_TEST:
      case EXPR_CALL_WITH_RESULT_ADDRESS:
      case EXPR_COMPARE:
      case EXPR_COMPARE_REGISTER:
      case EXPR_TEST_BIT:
      case EXPR_SHIFT_RIGHT_ASSIGN:
      case EXPR_SHIFT_LEFT_ASSIGN:
      case EXPR_AND_ASSIGN:
      case EXPR_XOR_ASSIGN:
      case EXPR_OR_ASSIGN:
      case EXPR_MULTIPLY_BYTES:
      case EXPR_MULTIPLY_WORDS:
      case EXPR_DECREMENT_IN_PLACE:
      case EXPR_INCREMENT_IN_PLACE:
        return 0;
      default:
        ccm_template_error(str_eval_en_unknown_binary_op);
        return 0;
    }
  }
  else if ( (opcode_class & EXPR_CLASS_BINARY) && (opcode_class & EXPR_CLASS_ASSIGNMENT) )
  {
    eval_en((SdsExpression *)tree->value_or_left);
    if ( !eval_en((SdsExpression *)tree->high_word_or_right) || result_is_void )
      return 0;
    switch ( opcode )
    {
      case EXPR_ADD_ASSIGN:
      case EXPR_SUBTRACT_ASSIGN:
      case EXPR_MULTIPLY_ASSIGN:
      case EXPR_DIVIDE_ASSIGN:
      case EXPR_REMAINDER_ASSIGN:
      case EXPR_SHIFT_RIGHT_ASSIGN:
      case EXPR_SHIFT_LEFT_ASSIGN:
      case EXPR_AND_ASSIGN:
      case EXPR_XOR_ASSIGN:
      case EXPR_OR_ASSIGN:
        if ( is_reference_expression(tree->value_or_left) )
        {
          no_pointer_scaling = 1;
          SdsExpression *assignment = make_assignment(opcode, (SdsExpression *)tree->value_or_left,
                                                      (SdsExpression *)tree->high_word_or_right);
          no_pointer_scaling = 0;
          *tree = *backend_convert_expression_type(assignment, &result_type);
        }
        return fold_constant_node(tree);
      default:
        return 0;
    }
  }
  else if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    SdsExpression *condition = (SdsExpression *)tree->value_or_left;
    SdsExpression *true_operand = (SdsExpression *)tree->high_word_or_right;
    SdsExpression *false_operand = (SdsExpression *)tree->flags_or_third;
    int constant = eval_en(condition);
    eval_en(true_operand);
    eval_en(false_operand);
    if ( !constant || result_is_void )
      return 0;
    *tree = *make_conditional((unsigned char *)condition, true_operand, false_operand);
    return fold_constant_node(tree);
  }
  else
  {
    return 0;
  }

  *tree = *backend_convert_expression_type(rebuilt, &result_type);
  tree->rewrite_owner = 0;
  return fold_constant_node(tree);
}
