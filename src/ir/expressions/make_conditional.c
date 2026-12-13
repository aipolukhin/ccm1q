#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl types_assignable(SdsTypeHeader *, SdsTypeHeader *, int);
extern int __cdecl cxx_conditional_operands_are_void(SdsExpression **left, SdsExpression **right);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_different_structure_types_at[];
extern int __cdecl make_int_constant(int);
extern char str_pointers_have_different_types_at[];
extern char str_member_pointers_have_different_t[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char str_invalid_type_combination_at[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl make_logical_not(unsigned char *);
extern int __cdecl make_ternary_node(char, int, int, int, int);
SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);

SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value)
{
  unsigned char *negated_condition;
  int swapped_condition;
  SdsExpression *swapped_first;
  SdsExpression *swapped_second;
  SdsTypeHeader target_type;
  SdsTypeHeader *second_value_type;
  SdsTypeHeader *first_value_type;
  unsigned char *decayed_condition;
  int tested_condition;

  decayed_condition = decay_operand(condition);
  first_value = (SdsExpression *)decay_operand(first_value);
  second_value = (SdsExpression *)decay_operand(second_value);
  target_type.kind_qualifiers = arithmetic_conversion_code(&first_value->type_header, &second_value->type_header);
  if ( target_type.kind_qualifiers )
  {
    target_type.derivation_count = 0;
    if ( !compiler_options.dialect || !types_assignable(first_value, second_value, 16) )
    {
      first_value = backend_convert_expression_type(first_value, &target_type);
      second_value = backend_convert_expression_type(second_value, &target_type);
    }
  }
  else
  {
    first_value_type = &first_value->type_header;
    second_value_type = &second_value->type_header;
    if ( compiler_options.dialect )
      cxx_conditional_operands_are_void(&first_value, &second_value);
    if ( !header_is_void(first_value_type) || !header_is_void(second_value_type) )
    {
      if ( type_base_code(first_value_type) == 10 && type_base_code(second_value_type) == 10 )
      {
        if ( !types_assignable(first_value_type, second_value_type, 0) )
        {
          ccm_raw_template_message(str_different_structure_types_at);
          return (SdsExpression *)make_int_constant(0);
        }
      }
      else if ( header_is_pointer(first_value_type) && header_is_pointer(second_value_type) )
      {
        if ( !types_assignable(first_value_type, second_value_type, 4) )
        {
          ccm_raw_template_message(str_pointers_have_different_types_at);
          return (SdsExpression *)make_int_constant(0);
        }
      }
      else if ( derivation_has_kind16(first_value_type) && derivation_has_kind16(second_value_type) )
      {
        if ( !types_assignable(first_value_type, second_value_type, 1) )
        {
          ccm_raw_template_message(str_member_pointers_have_different_t);
          return (SdsExpression *)make_int_constant(0);
        }
      }
      else if ( CCM1Q_LOW_U8(first_value_type[1].derivation_index) == 8
             && (*(unsigned short *)&first_value_type[1].kind_qualifiers & 8) == 0
             && !first_value_type[3].derivation_table
             && ccm_header_is_integer(first_value_type)
             && header_is_pointer(second_value_type) )
      {
        copy_words8(&target_type, second_value_type);
        first_value = backend_convert_expression_type(first_value, &target_type);
      }
      else
      {
        if ( CCM1Q_LOW_U8(second_value_type[1].derivation_index) != 8
          || (*(unsigned short *)&second_value_type[1].kind_qualifiers & 8) != 0
          || second_value_type[3].derivation_table
          || !ccm_header_is_integer(second_value_type)
          || !header_is_pointer(first_value_type) )
        {
          ccm_raw_template_message(str_invalid_type_combination_at);
          return (SdsExpression *)make_int_constant(0);
        }
        copy_words8(&target_type, first_value_type);
        second_value = backend_convert_expression_type(second_value, &target_type);
      }
    }
  }
  negated_condition = (unsigned char *)make_logical_not(decayed_condition);
  tested_condition = make_logical_not(negated_condition);
  if ( *(unsigned char *)(tested_condition + 10) != 8 || (*(unsigned short *)(tested_condition + 8) & 8) != 0 )
  {
    copy_words8(&target_type, first_value);
    if ( first_value->opcode == EXPR_CONSTANT || second_value->opcode != EXPR_CONSTANT )
    {
      return (SdsExpression *)make_ternary_node(EXPR_CONDITIONAL, tested_condition, (int)first_value, (int)second_value, (int)&target_type);
    }
    else
    {
      swapped_second = first_value;
      swapped_first = second_value;
      swapped_condition = make_logical_not((unsigned char *)tested_condition);
      return (SdsExpression *)make_ternary_node(EXPR_CONDITIONAL, swapped_condition, (int)swapped_first, (int)swapped_second, (int)&target_type);
    }
  }
  else if ( *(unsigned int *)(tested_condition + 28) )
  {
    return first_value;
  }
  else
  {
    return second_value;
  }
}
