#include "compiler_abi.h"
#include "expression_operands.h"

int ccm_add_fp(unsigned int *output, const unsigned int *first, const unsigned int *second);
int ccm_header_is_integer(SdsTypeHeader *type_header);
int ccm_multiply_fp(unsigned int *output, const unsigned int *first, const unsigned int *second);
void normalize_constant(SdsExpression *node);
int integer_kind_code(SdsTypeHeader *type_header);
int fits_kind(int, int, int);
extern short ccm_type_widths[];
extern int low_bit_masks[34];
int backend_type_size_bytes(SdsTypeHeader *type_header);
unsigned int make_complement(SdsExpression *node);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
unsigned int make_comma_expression(int, SdsExpression *, SdsExpression *);
int nonzero(unsigned int *);
int ccm_header_is_floating(unsigned char *);
extern int add_constant_first_threshold;
extern char keep_single_bit_constant_second;
int is_single_bit_in(int, int, int);
int make_node(char, int, int, int);
SdsExpression *make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second)
{
  SdsExpression *complemented_first;
  SdsExpression *converted_inner_constant;
  SdsExpression *constant_operand;
  unsigned int constant_magnitude;
  int constant_value;
  SdsExpression *inner_constant;
  SdsExpression *inner_operand;
  SdsExpression *converted_inner_operand;
  int folded_addend;
  char addend_kind_code;
  SdsExpression *addend_constant;
  SdsExpression *leading_constant;
  SdsExpression *first_node;
  SdsTypeHeader operand_type;
  int all_ones_mask;

  while ( 1 )
  {
    first_node = first;
    if ( expression_is_literal(first) && expression_is_literal(second) )
    {
      switch ( opcode )
      {
        case EXPR_ADD:
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left += second->value_or_left;
          else
            ccm_add_fp(&first->value_or_left, &first->value_or_left, &second->value_or_left);
          break;
        case EXPR_MULTIPLY:
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left *= second->value_or_left;
          else
            ccm_multiply_fp(&first->value_or_left, &first->value_or_left, &second->value_or_left);
          break;
        case EXPR_BITWISE_AND:
          first->value_or_left &= second->value_or_left;
          break;
        case EXPR_BITWISE_XOR:
          first->value_or_left ^= second->value_or_left;
          break;
        case EXPR_BITWISE_OR:
          first->value_or_left |= second->value_or_left;
          break;
        default:
          break;
      }
      normalize_constant(first);
      return first;
    }
    if ( first->opcode == EXPR_CONSTANT )
    {
      leading_constant = first;
      first = second;
      second = leading_constant;
      first_node = first;
    }
    if ( expression_is_literal(second)
      && ccm_header_is_integer(&second->type_header) )
    {
      if ( second->value_or_left )
      {
        if ( opcode == EXPR_ADD && ccm_header_is_integer(&first_node->type_header) && first_node->opcode == EXPR_ADD )
        {
          addend_constant = (SdsExpression *)first_node->high_word_or_right;
          if ( !expression_is_literal(addend_constant) )
            addend_constant = (SdsExpression *)first->value_or_left;
          if ( expression_is_literal(addend_constant) )
          {
            folded_addend = (int)addend_constant->value_or_left + second->value_or_left;
            addend_kind_code = integer_kind_code(&addend_constant->type_header);
            if ( (addend_kind_code & 0xF) != 0 )
            {
              if ( fits_kind(folded_addend, 8 * ccm_type_widths[addend_kind_code & 0xF], (addend_kind_code & 0x20) == 0) )
              {
                addend_constant->value_or_left = folded_addend;
                return first;
              }
            }
          }
        }
        first_node = first;
        all_ones_mask = low_bit_masks[8 * backend_type_size_bytes(&second->type_header)];
        if ( (all_ones_mask & (int)second->value_or_left) == all_ones_mask )
        {
          if ( opcode == EXPR_BITWISE_AND )
            return first;
          if ( opcode == EXPR_BITWISE_XOR )
          {
            operand_type = first->type_header;
            complemented_first = (SdsExpression *)make_complement(first);
            return backend_convert_expression_type(complemented_first, &operand_type);
          }
        }
      }
      else
      {
        if ( opcode == EXPR_ADD || opcode == EXPR_BITWISE_OR || opcode == EXPR_BITWISE_XOR )
          return first;
        if ( opcode == EXPR_BITWISE_AND || opcode == EXPR_MULTIPLY )
          return (SdsExpression *)make_comma_expression(EXPR_COMMA, first, second);
      }
    }
    else if ( expression_is_literal(second)
           && !nonzero(&second->value_or_left) )
    {
      if ( opcode == EXPR_ADD )
        return first;
      if ( opcode == EXPR_MULTIPLY )
        return (SdsExpression *)make_comma_expression(EXPR_COMMA, first, second);
    }
    if ( (char)first_node->opcode != opcode
      || (opcode == EXPR_ADD || opcode == EXPR_MULTIPLY) && first_node->flags_or_third && ccm_header_is_floating((unsigned char *)&first_node->type_header)
      || !expression_is_literal(second) )
    {
      break;
    }
    inner_operand = (SdsExpression *)first_node->value_or_left;
    inner_constant = (SdsExpression *)first_node->high_word_or_right;
    if ( inner_operand->opcode == EXPR_CONSTANT )
    {
      inner_operand = (SdsExpression *)first_node->high_word_or_right;
      inner_constant = (SdsExpression *)first_node->value_or_left;
    }
    if ( !expression_is_literal(inner_constant) )
      break;
    operand_type = second->type_header;
    converted_inner_operand = backend_convert_expression_type(inner_operand, &operand_type);
    converted_inner_constant = backend_convert_expression_type(inner_constant, &operand_type);
    second = make_binary_folded(opcode, converted_inner_constant, second);
    first = converted_inner_operand;
  }
  if ( expression_is_literal(second) && ccm_header_is_integer(&second->type_header) )
  {
    constant_value = (int)second->value_or_left;
    constant_magnitude = constant_value;
    if ( constant_value < 0 )
      constant_magnitude = 0u - constant_magnitude;
    if ( opcode == EXPR_MULTIPLY
      || opcode == EXPR_ADD && constant_magnitude > (unsigned int)add_constant_first_threshold
      || opcode != EXPR_ADD
      && (!keep_single_bit_constant_second
       || !is_single_bit_in(constant_value, 0, 32)
       && !is_single_bit_in(~constant_value, 0, 32)) )
    {
      constant_operand = second;
      second = first;
      first = constant_operand;
    }
  }
  return (SdsExpression *)make_node(opcode, (int)first, (int)second, (int)second);
}
