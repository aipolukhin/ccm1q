#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl fold_constant_node(const SdsExpression *node);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern char no_pointer_scaling;
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *node);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl is_reference_expression(int);
extern SdsExpression *__cdecl make_conditional(unsigned char *, SdsExpression *node, SdsExpression *);
extern SdsExpression *__cdecl make_binary_expression(int, SdsExpression *first, SdsExpression *second);
extern SdsExpression *__cdecl make_comparison_expression(int, SdsExpression *, SdsExpression *node);
extern int __cdecl ccm_template_error(char *Source);
extern char str_eval_en_unknown_binary_op[];
extern SdsExpression *__cdecl make_negate(SdsExpression *node);
extern SdsExpression *__cdecl make_complement(SdsExpression *node);
extern int __cdecl make_logical_not(unsigned char *);
extern char str_eval_en_unknown_unary_op[];
int __cdecl eval_en(int folded_expression);

int __cdecl eval_en(int folded_expression)
{
  int result;
  unsigned char *inner_not;
  SdsExpression *assignment_node;
  SdsExpression *conditional_node;
  int condition_constant;
  unsigned char *condition;
  SdsExpression *false_operand;
  SdsExpression *true_operand;
  SdsExpression *assignment_converted;
  int binary_rebuilt;
  int left_constant;
  SdsExpression *left_operand;
  int right_constant;
  SdsExpression *right_operand;
  SdsExpression *binary_node;
  SdsExpression *binary_converted;
  int unary_rebuilt;
  SdsExpression *unary_operand;
  SdsExpression *unary_node;
  SdsExpression *unary_converted;
  SdsTypeHeader type_header;
  int result_is_void;
  int expression_opcode;

  if ( !folded_expression )
    return 0;
  expression_opcode = (char)((const SdsExpression *)folded_expression)->opcode;
  if ( (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_LEAF) != 0 )
    return fold_constant_node((const SdsExpression *)folded_expression);
  copy_words8(&type_header, (unsigned int *)folded_expression);
  result_is_void = header_is_void(&type_header);
  if ( compiler_options.dialect && derivation_has_kind8(&type_header) )
    return 0;
  if ( (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_UNARY) == 0 || (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
  {
    if ( (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_BINARY) == 0 || (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    {
      if ( (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_BINARY) != 0 && (backend_opcode_class_flags[expression_opcode] & EXPR_CLASS_ASSIGNMENT) != 0 )
      {
        eval_en(*(unsigned int *)(folded_expression + 28));
        if ( !eval_en(*(unsigned int *)(folded_expression + 32)) || result_is_void )
        {
          return 0;
        }
        else
        {
          switch ( expression_opcode )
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
              if ( is_reference_expression(*(unsigned int *)(folded_expression + 28)) )
              {
                no_pointer_scaling = 1;
                assignment_node = make_assignment(expression_opcode, *(unsigned char **)(folded_expression + 28), *(SdsExpression **)(folded_expression + 32));
                no_pointer_scaling = 0;
                assignment_converted = backend_convert_expression_type(assignment_node, &type_header);
                copy_words48((ccm1q_expression_view *)folded_expression, (const ccm1q_expression_view *)assignment_converted);
              }
              result = fold_constant_node((const SdsExpression *)folded_expression);
              break;
            default:
              return 0;
          }
        }
      }
      else if ( expression_opcode == EXPR_CONDITIONAL || expression_opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        condition = *(unsigned char **)(folded_expression + 28);
        true_operand = *(SdsExpression **)(folded_expression + 32);
        false_operand = *(SdsExpression **)(folded_expression + 36);
        condition_constant = eval_en((int)condition);
        eval_en((int)true_operand);
        eval_en((int)false_operand);
        if ( !condition_constant || result_is_void )
        {
          return 0;
        }
        else
        {
          conditional_node = make_conditional(condition, true_operand, false_operand);
          copy_words48((ccm1q_expression_view *)folded_expression, (const ccm1q_expression_view *)conditional_node);
          return fold_constant_node((const SdsExpression *)folded_expression);
        }
      }
      else
      {
        return 0;
      }
    }
    else
    {
      left_operand = *(SdsExpression **)(folded_expression + 28);
      right_operand = *(SdsExpression **)(folded_expression + 32);
      left_constant = eval_en((int)left_operand);
      right_constant = eval_en((int)right_operand);
      if ( !left_constant && !right_constant || expression_opcode != EXPR_COMMA && result_is_void )
        return 0;
      switch ( expression_opcode )
      {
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
          binary_rebuilt = 0;
          break;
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
          binary_rebuilt = 1;
          binary_node = make_binary_expression(expression_opcode, left_operand, right_operand);
          no_pointer_scaling = 0;
          break;
        case EXPR_EQUAL:
        case EXPR_NOT_EQUAL:
        case EXPR_LESS:
        case EXPR_GREATER:
        case EXPR_LESS_EQUAL:
        case EXPR_GREATER_EQUAL:
          binary_rebuilt = 1;
          binary_node = make_comparison_expression(expression_opcode, left_operand, right_operand);
          break;
        default:
          ccm_template_error(str_eval_en_unknown_binary_op);
          break;
      }
      if ( binary_rebuilt )
      {
        binary_converted = backend_convert_expression_type(binary_node, &type_header);
        copy_words48((ccm1q_expression_view *)folded_expression, (const ccm1q_expression_view *)binary_converted);
        *(unsigned int *)(folded_expression + 12) = 0;
        return fold_constant_node((const SdsExpression *)folded_expression);
      }
      else
      {
        return 0;
      }
    }
  }
  else
  {
    unary_operand = *(SdsExpression **)(folded_expression + 28);
    if ( !eval_en((int)unary_operand) || result_is_void )
      return 0;
    switch ( expression_opcode )
    {
      case EXPR_NEGATE:
        unary_rebuilt = 1;
        unary_node = make_negate(unary_operand);
        break;
      case EXPR_COMPLEMENT:
        unary_rebuilt = 1;
        unary_node = make_complement(unary_operand);
        break;
      case EXPR_LOGICAL_NOT:
        unary_rebuilt = 1;
        if ( *(unsigned int *)(folded_expression + 36) )
        {
          unary_node = (SdsExpression *)make_logical_not(unary_operand);
        }
        else
        {
          inner_not = (unsigned char *)make_logical_not(unary_operand);
          unary_node = (SdsExpression *)make_logical_not(inner_not);
        }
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
        unary_rebuilt = 0;
        break;
      case EXPR_CONVERT:
        unary_rebuilt = 1;
        unary_node = unary_operand;
        break;
      default:
        ccm_template_error(str_eval_en_unknown_unary_op);
        break;
    }
    if ( unary_rebuilt )
    {
      unary_converted = backend_convert_expression_type(unary_node, &type_header);
      copy_words48((ccm1q_expression_view *)folded_expression, (const ccm1q_expression_view *)unary_converted);
      *(unsigned int *)(folded_expression + 12) = 0;
      return fold_constant_node((const SdsExpression *)folded_expression);
    }
    else
    {
      return 0;
    }
  }
  return result;
}
