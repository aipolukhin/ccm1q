#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl types_compatible(unsigned char *, unsigned char *);
extern int __cdecl same_type_class(unsigned char *left_address, unsigned char *right_address);
extern int compare_saw_volatile;
extern unsigned int __cdecl ispvol(unsigned int);
extern int __cdecl ccm_compare_fp(int, int);
extern int __cdecl ccm_header_is_floating(unsigned char *);
int __cdecl expressions_equal(int left_address, int right_address, int comparison_mode);

int __cdecl expressions_equal(int left_address, int right_address, int comparison_mode)
{
  int right_operands_equal;
  const SdsExpression *left = (const SdsExpression *)left_address;
  const SdsExpression *right = (const SdsExpression *)right_address;
  char exchanged;
  int opcode;

  if ( !left_address || !right_address )
    return right_address == left_address;
  opcode = (char)left->opcode;
  if ( (char)right->opcode != opcode )
    return 0;
  if ( opcode == EXPR_LOGICAL_NOT && right->flags_or_third != left->flags_or_third )
    return 0;
  if ( !comparison_mode && !types_compatible((unsigned char *)&right->type_header, (unsigned char *)&left->type_header) )
    return 0;
  if ( comparison_mode == 1 && !same_type_class((unsigned char *)&right->type_header, (unsigned char *)&left->type_header) )
    return 0;
  if ( opcode == EXPR_INDIRECTION )
  {
    if ( ((left->flags ^ right->flags) & 0x30) != 0 )
      return 0;
    if ( ispvol(left->value_or_left) || ispvol(right->value_or_left) )
      compare_saw_volatile = 1;
  }
  switch ( opcode )
  {
    case EXPR_VOID:
    case EXPR_NO_VALUE:
      return 1;
    case EXPR_REGISTER:
    case EXPR_CONDITION_CODES:
      return right->value_or_left == left->value_or_left;
    case EXPR_CONSTANT:
      if ( ccm_header_is_floating((unsigned char *)&left->type_header) )
        return ccm_compare_fp((int)&left->value_or_left, (int)&right->value_or_left) == 0;
      else
        return ((left->flags ^ right->flags) & 8) == 0
            && right->value_or_left == left->value_or_left;
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
    case EXPR_VARIABLE:
      return right->value_or_left == left->value_or_left && right->high_word_or_right == left->high_word_or_right;
    default:
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
      {
        return 0;
      }
      else
      {
        if ( opcode == EXPR_INDIRECTION && ((left->flags ^ right->flags) & 3) != 0 )
          return 0;
        if ( (opcode == EXPR_CALL_WITH_ARGUMENTS || opcode == EXPR_CALL_NO_ARGUMENTS) && right->flags_or_third != left->flags_or_third )
          return 0;
        exchanged = 0;
        if ( !expressions_equal(left->value_or_left, right->value_or_left, 1) )
        {
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0
            || opcode != EXPR_ADD && opcode != EXPR_MULTIPLY
                && opcode != EXPR_MULTIPLY_BYTES && opcode != EXPR_MULTIPLY_WORDS
                && opcode != EXPR_BITWISE_OR && opcode != EXPR_BITWISE_XOR
                && opcode != EXPR_BITWISE_AND && opcode != EXPR_TEST_BIT
            || !expressions_equal(left->high_word_or_right, right->value_or_left, 1) )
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
            right_operands_equal = expressions_equal(left->value_or_left, right->high_word_or_right, 1);
          else
            right_operands_equal = expressions_equal(left->high_word_or_right, right->high_word_or_right, 1);
          if ( right_operands_equal )
          {
            if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
              return 1;
            else
              return expressions_equal(left->flags_or_third, right->flags_or_third, 1);
          }
          else
          {
            return 0;
          }
        }
      }
  }
}
