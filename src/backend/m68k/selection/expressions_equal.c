#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"
#include "expression_operands.h"

int types_compatible(unsigned char *, unsigned char *);
int same_type_class(unsigned char *left_address, unsigned char *right_address);
extern int compare_saw_volatile;
unsigned int ispvol(unsigned int);
int ccm_compare_fp(int, int);
int expressions_equal(const SdsExpression *left, const SdsExpression *right, int comparison_mode)
{
  int right_operands_equal;
  char exchanged;
  int opcode;

  if ( !left || !right )
    return right == left;
  opcode = (char)left->opcode;
  if ( (char)right->opcode != opcode )
    return 0;
  if ( opcode == EXPR_LOGICAL_NOT && right->logical_not_options != left->logical_not_options )
    return 0;
  if ( !comparison_mode && !types_compatible((unsigned char *)&right->type_header, (unsigned char *)&left->type_header) )
    return 0;
  if ( comparison_mode == 1 && !same_type_class((unsigned char *)&right->type_header, (unsigned char *)&left->type_header) )
    return 0;
  if ( opcode == EXPR_INDIRECTION )
  {
    if ( ((left->flags ^ right->flags) & 0x30) != 0 )
      return 0;
    if ( ispvol((unsigned int)left->left_operand) || ispvol((unsigned int)right->left_operand) )
      compare_saw_volatile = 1;
  }
  switch ( opcode )
  {
    case EXPR_VOID:
    case EXPR_NO_VALUE:
      return 1;
    case EXPR_REGISTER:
      return right->register_id == left->register_id;
    case EXPR_CONDITION_CODES:
      return right->condition_code == left->condition_code;
    case EXPR_CONSTANT:
      if ( ccm_header_is_floating((unsigned char *)&left->type_header) )
        return ccm_compare_fp((int)left->constant_words, (int)right->constant_words) == 0;
      else
        return ((left->flags ^ right->flags) & 8) == 0
            && right->constant_word == left->constant_word;
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
    case EXPR_VARIABLE:
      return right->symbol == left->symbol && right->symbol_addend == left->symbol_addend;
    default:
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
      {
        return 0;
      }
      else
      {
        if ( opcode == EXPR_INDIRECTION && ((left->flags ^ right->flags) & 3) != 0 )
          return 0;
        if ( (opcode == EXPR_CALL_WITH_ARGUMENTS || opcode == EXPR_CALL_NO_ARGUMENTS) && right->argument_stack_bytes != left->argument_stack_bytes )
          return 0;
        exchanged = 0;
        if ( !expressions_equal(left->left_operand, right->left_operand, 1) )
        {
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0
            || opcode != EXPR_ADD && opcode != EXPR_MULTIPLY
                && opcode != EXPR_MULTIPLY_BYTES && opcode != EXPR_MULTIPLY_WORDS
                && opcode != EXPR_BITWISE_OR && opcode != EXPR_BITWISE_XOR
                && opcode != EXPR_BITWISE_AND && opcode != EXPR_TEST_BIT
            || !expressions_equal(left->right_operand, right->left_operand, 1) )
          {
            return 0;
          }
          exchanged = 1;
        }
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 )
        {
          return 1;
        }
        else
        {
          if ( exchanged )
            right_operands_equal = expressions_equal(left->left_operand, right->right_operand, 1);
          else
            right_operands_equal = expressions_equal(left->right_operand, right->right_operand, 1);
          if ( right_operands_equal )
          {
            if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
              return 1;
            else
              return expressions_equal(left->third_operand, right->third_operand, 1);
          }
          else
          {
            return 0;
          }
        }
      }
  }
}
