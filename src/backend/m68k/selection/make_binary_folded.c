#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl ccm_add_fp(unsigned int *, unsigned int *, SdsDerivationEntry **);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_multiply_fp(unsigned int *, unsigned int *, SdsDerivationEntry **);
extern void __cdecl normalize_constant(SdsExpression *node);
extern int __cdecl integer_kind_code(SdsTypeHeader *type_header);
extern int __cdecl fits_kind(int, int, int);
extern short ccm_type_widths[];
extern int low_bit_masks[34];
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl make_complement(SdsExpression *node);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl nonzero(unsigned int *);
extern int __cdecl ccm_header_is_floating(unsigned char *);
extern int add_constant_first_threshold;
extern char keep_single_bit_constant_second;
extern int __cdecl is_single_bit_in(int, int, int);
extern int __cdecl make_node(char, int, int, int);
SdsExpression *__cdecl make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second);

SdsExpression *__cdecl make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second)
{
  SdsExpression *complemented_first;
  SdsExpression *converted_inner_constant;
  int addend_is_left;
  int addend_is_right;
  SdsExpression *constant_operand;
  unsigned int constant_magnitude;
  int constant_value;
  SdsExpression *inner_constant;
  SdsExpression *inner_operand;
  SdsExpression *converted_inner_operand;
  int folded_addend;
  char addend_kind_code;
  SdsTypeHeader *addend_constant;
  SdsExpression *leading_constant;
  SdsExpression *first_node;
  SdsTypeHeader operand_type;
  int all_ones_mask;
  SdsTypeHeader *second_type;

  while ( 1 )
  {
    first_node = first;
    second_type = &second->type_header;
    if ( first->opcode == EXPR_CONSTANT
      && (first->flags & 8) == 0
      && CCM1Q_LOW_U8(second_type[1].derivation_index) == 8
      && (*(unsigned short *)&second_type[1].kind_qualifiers & 8) == 0 )
    {
      switch ( opcode )
      {
        case EXPR_ADD:
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left += (unsigned int)second_type[3].derivation_table;
          else
            ccm_add_fp(&first->value_or_left, &first->value_or_left, &second_type[3].derivation_table);
          break;
        case EXPR_MULTIPLY:
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left *= (unsigned int)second_type[3].derivation_table;
          else
            ccm_multiply_fp(&first->value_or_left, &first->value_or_left, &second_type[3].derivation_table);
          break;
        case EXPR_BITWISE_AND:
          first->value_or_left &= (unsigned int)second_type[3].derivation_table;
          break;
        case EXPR_BITWISE_XOR:
          first->value_or_left ^= (unsigned int)second_type[3].derivation_table;
          break;
        case EXPR_BITWISE_OR:
          first->value_or_left |= (unsigned int)second_type[3].derivation_table;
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
      second_type = &leading_constant->type_header;
    }
    if ( CCM1Q_LOW_U8(second_type[1].derivation_index) == 8
      && (*(unsigned short *)&second_type[1].kind_qualifiers & 8) == 0
      && ccm_header_is_integer(second_type) )
    {
      if ( second_type[3].derivation_table )
      {
        if ( opcode == EXPR_ADD && ccm_header_is_integer(&first_node->type_header) && first_node->opcode == EXPR_ADD )
        {
          addend_constant = (SdsTypeHeader *)first_node->high_word_or_right;
          addend_is_right = CCM1Q_LOW_U8(addend_constant[1].derivation_index) == 8
            && (*(unsigned short *)&addend_constant[1].kind_qualifiers & 8) == 0;
          if ( addend_is_right
            || ((addend_constant = (SdsTypeHeader *)first->value_or_left,
                 CCM1Q_LOW_U8(addend_constant[1].derivation_index) != 8)
             || (*(unsigned short *)&addend_constant[1].kind_qualifiers & 8) != 0
              ? (addend_is_left = 0)
              : (addend_is_left = 1),
                addend_is_left) )
          {
            folded_addend = (int)addend_constant[3].derivation_table + second->value_or_left;
            addend_kind_code = integer_kind_code(addend_constant);
            if ( (addend_kind_code & 0xF) != 0 )
            {
              if ( fits_kind(folded_addend, 8 * ccm_type_widths[addend_kind_code & 0xF], (addend_kind_code & 0x20) == 0) )
              {
                addend_constant[3].derivation_table = (SdsDerivationEntry *)folded_addend;
                return first;
              }
            }
          }
        }
        first_node = first;
        second_type = &second->type_header;
        all_ones_mask = low_bit_masks[8 * backend_type_size_bytes(&second->type_header)];
        if ( (all_ones_mask & (int)second_type[3].derivation_table) == all_ones_mask )
        {
          if ( opcode == EXPR_BITWISE_AND )
            return first;
          if ( opcode == EXPR_BITWISE_XOR )
          {
            copy_words8(&operand_type, first);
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
    else if ( CCM1Q_LOW_U8(second_type[1].derivation_index) == 8
           && (*(unsigned short *)&second_type[1].kind_qualifiers & 8) == 0
           && !nonzero(&second_type[3].derivation_table) )
    {
      if ( opcode == EXPR_ADD )
        return first;
      if ( opcode == EXPR_MULTIPLY )
        return (SdsExpression *)make_comma_expression(EXPR_COMMA, first, second);
    }
    if ( (char)first_node->opcode != opcode
      || (opcode == EXPR_ADD || opcode == EXPR_MULTIPLY) && first_node->flags_or_third && ccm_header_is_floating(first_node)
      || CCM1Q_LOW_U8(second_type[1].derivation_index) != 8
      || (*(unsigned short *)&second_type[1].kind_qualifiers & 8) != 0 )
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
    if ( inner_constant->opcode != EXPR_CONSTANT || (inner_constant->flags & 8) != 0 )
      break;
    copy_words8(&operand_type, second);
    converted_inner_operand = backend_convert_expression_type(inner_operand, &operand_type);
    converted_inner_constant = backend_convert_expression_type(inner_constant, &operand_type);
    second = make_binary_folded(opcode, converted_inner_constant, second);
    first = converted_inner_operand;
  }
  second_type = &second->type_header;
  if ( second->opcode == EXPR_CONSTANT && (*(unsigned short *)&second_type[1].kind_qualifiers & 8) == 0 && ccm_header_is_integer(second_type) )
  {
    constant_value = (int)second_type[3].derivation_table;
    constant_magnitude = constant_value;
    if ( constant_value < 0 )
      constant_magnitude = -constant_value;
    if ( opcode == EXPR_MULTIPLY
      || opcode == EXPR_ADD && constant_magnitude > add_constant_first_threshold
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
