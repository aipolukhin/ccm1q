#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned int __cdecl backend_type_size_bytes(int);
extern int multiply_method_a;
extern int multiply_method_b;
extern unsigned int __cdecl make_negate(int);
extern unsigned int __cdecl copy_expression_tree(int);
extern unsigned int __cdecl copy_words8(unsigned char *, int);
extern unsigned int __cdecl make_temporary(unsigned char *);
extern unsigned int __cdecl make_assignment(int, int, int);
extern char temporaries_closed;
extern unsigned int __cdecl has_side_effects(int);
extern unsigned int __cdecl make_int_constant(unsigned int);
extern unsigned int __cdecl make_shift_expression(int, int, int);
extern unsigned int __cdecl make_addition_expression(int, int);
extern int __cdecl effects_of(int);
extern unsigned int __cdecl make_comma_expression(int, int, int);
int __cdecl multiply_by_constant(int constant_node, int operand);

int __cdecl multiply_by_constant(int constant_node, int operand)
{
  int result;
  int temporary_copy;
  int add_shift_count;
  int add_operand_copy;
  int final_add_shift;
  int sub_shift_count;
  int sub_operand_copy;
  int negated_operand;
  int final_sub_shift;
  int nothing_subtracted;
  unsigned char operand_type[8];
  int operand_temporary;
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
  int constant_view;
  int product;
  int pending_shift;
  int magnitude;
  int operand_effects;

  constant_view = constant_node;
  multiplier = *(unsigned int *)(constant_node + 28);
  top_bit_position = 0;
  add_terms = 0;
  sub_terms = 0;
  type_bytes = backend_type_size_bytes(constant_node);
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
      product = 0;
      if ( compiler_options.force_additive_constant_products || compiler_options.force_subtractive_constant_products || term_limit >= add_terms || term_limit >= sub_terms )
      {
        if ( temporaries_closed
          || !add_terms
          || !sub_terms
          || !has_side_effects(operand)
          && (*(unsigned char *)(operand + 10) != 19 || (backend_opcode_class_flags[*(char *)(*(unsigned int *)(operand + 28) + 10)] & EXPR_CLASS_LEAF) != 0)
          && (*(unsigned char *)(operand + 10) == 19 || (backend_opcode_class_flags[*(char *)(operand + 10)] & EXPR_CLASS_LEAF) != 0) )
        {
          product = copy_expression_tree(operand);
        }
        else
        {
          copy_words8(operand_type, operand);
          operand_temporary = make_temporary(operand_type);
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
    operand_effects = effects_of(operand);
    result = make_int_constant(0);
    if ( operand_effects )
      return make_comma_expression(EXPR_COMMA, operand_effects, result);
  }
  return result;
}
