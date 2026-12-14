#include "compiler_abi.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "options_file.h"
#include "compiler_operators.h"

int backend_type_size_bytes(SdsTypeHeader *type);
extern int multiply_method_a;
extern int multiply_method_b;
SdsExpression *make_negate(SdsExpression *node);
SdsExpression *make_temporary(SdsTypeHeader *type);
extern char temporaries_closed;
int has_side_effects(int);
SdsExpression *make_addition_expression(SdsExpression *left, SdsExpression *right);
int effects_of(int);
SdsExpression *multiply_by_constant(SdsExpression *constant_node, SdsExpression *operand)
{
  SdsExpression *result;
  SdsExpression *temporary_copy;
  SdsExpression *add_shift_count;
  SdsExpression *add_operand_copy;
  SdsExpression *final_add_shift;
  SdsExpression *sub_shift_count;
  SdsExpression *sub_operand_copy;
  SdsExpression *negated_operand;
  SdsExpression *final_sub_shift;
  int nothing_subtracted;
  SdsTypeHeader operand_type;
  SdsExpression *operand_temporary;
  int add_terms;
  int term_limit;
  unsigned int bit;
  int multiplier;
  int negated_magnitude;
  int bit_position;
  int top_bit_position;
  int type_bytes;
  int multiplier_negative;
  int sub_terms;
  SdsExpression *product;
  int pending_shift;
  int magnitude;
  SdsExpression *operand_effects;

  multiplier = constant_node->constant_word;
  top_bit_position = 0;
  add_terms = 0;
  sub_terms = 0;
  type_bytes = backend_type_size_bytes(&constant_node->type_header);
  if ( type_bytes == 4 )
  {
    if ( compiler_options.multiply_32bit_term_limit )
    {
      if ( (unsigned short)compiler_options.multiply_32bit_term_limit == 0xFFFF )
        term_limit = 0;
      else
        term_limit = (unsigned short)compiler_options.multiply_32bit_term_limit;
    }
    else
    {
      term_limit = multiply_method_a;
    }
  }
  else if ( compiler_options.multiply_narrow_term_limit )
  {
    if ( (unsigned short)compiler_options.multiply_narrow_term_limit == 0xFFFF )
      term_limit = 0;
    else
      term_limit = (unsigned short)compiler_options.multiply_narrow_term_limit;
  }
  else
  {
    term_limit = multiply_method_b;
  }
  bit_position = 8 * type_bytes - 1;
  bit = 1 << (8 * type_bytes - 1);
  multiplier_negative = (bit & multiplier) != 0;
  if ( (bit & multiplier) != 0 )
    magnitude = -multiplier;
  else
    magnitude = multiplier;
  negated_magnitude = -magnitude;
  if ( magnitude )
  {
    if ( magnitude == 1 )
    {
      if ( multiplier_negative )
        return make_negate(operand);
      else
        return operand;
    }
    else
    {
      while ( bit )
      {
        if ( (bit & magnitude) != 0 )
        {
          if ( top_bit_position )
            ++add_terms;
          else
            top_bit_position = bit_position;
        }
        if ( top_bit_position && (bit & negated_magnitude) != 0 )
          ++sub_terms;
        bit >>= 1;
        --bit_position;
      }
      const SdsExpression *multiplicand = operand;
      product = 0;
      if ( compiler_options.force_additive_constant_products || compiler_options.force_subtractive_constant_products || term_limit >= add_terms || term_limit >= sub_terms )
      {
        if ( temporaries_closed
          || !add_terms
          || !sub_terms
          || !has_side_effects((int)operand)
          && (multiplicand->opcode != EXPR_INDIRECTION || (backend_opcode_class_flags[(signed char)(multiplicand->left_operand)->opcode] & EXPR_CLASS_LEAF) != 0)
          && (multiplicand->opcode == EXPR_INDIRECTION || (backend_opcode_class_flags[(signed char)multiplicand->opcode] & EXPR_CLASS_LEAF) != 0) )
        {
          product = copy_expression_tree(operand);
        }
        else
        {
          operand_type = operand->type_header;
          operand_temporary = make_temporary(&operand_type);
          temporary_copy = copy_expression_tree(operand_temporary);
          product = make_assignment(EXPR_ASSIGN, temporary_copy, operand);
          operand = operand_temporary;
        }
        if ( !compiler_options.force_additive_constant_products && (compiler_options.force_subtractive_constant_products || sub_terms < add_terms) )
        {
          bit = 1 << (top_bit_position - 1);
          negated_magnitude = -magnitude;
          pending_shift = 1;
          nothing_subtracted = 1;
          while ( bit )
          {
            ++pending_shift;
            if ( (bit & negated_magnitude) != 0 )
            {
              sub_shift_count = make_int_constant(pending_shift);
              product = make_shift_expression(EXPR_SHIFT_LEFT, product, sub_shift_count);
              sub_operand_copy = copy_expression_tree(operand);
              negated_operand = make_negate(sub_operand_copy);
              product = make_addition_expression(product, negated_operand);
              pending_shift = 0;
              nothing_subtracted = 0;
            }
            bit >>= 1;
          }
          if ( nothing_subtracted )
            --pending_shift;
          if ( pending_shift )
          {
            final_sub_shift = make_int_constant(pending_shift);
            product = make_shift_expression(EXPR_SHIFT_LEFT, product, final_sub_shift);
          }
        }
        else
        {
          pending_shift = 0;
          for ( bit = 1 << (top_bit_position - 1); bit; bit >>= 1 )
          {
            ++pending_shift;
            if ( (bit & magnitude) != 0 )
            {
              add_shift_count = make_int_constant(pending_shift);
              product = make_shift_expression(EXPR_SHIFT_LEFT, product, add_shift_count);
              add_operand_copy = copy_expression_tree(operand);
              product = make_addition_expression(product, add_operand_copy);
              pending_shift = 0;
            }
          }
          if ( pending_shift )
          {
            final_add_shift = make_int_constant(pending_shift);
            product = make_shift_expression(EXPR_SHIFT_LEFT, product, final_add_shift);
          }
        }
        if ( multiplier_negative )
          return make_negate(product);
        else
          return product;
      }
      else
      {
        return product;
      }
    }
  }
  else
  {
    operand_effects = (SdsExpression *)effects_of((int)operand);
    result = make_int_constant(0);
    if ( operand_effects )
      return make_comma_expression(EXPR_COMMA, operand_effects, result);
  }
  return result;
}
