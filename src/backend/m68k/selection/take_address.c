#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_take_address_of_field[];
extern int __cdecl make_int_constant(int);
extern char str_cannot_take_address_of_register[];
extern int __cdecl cxx_note_addressed_symbol(SdsExpression *, int);
extern SdsExpression *__cdecl make_address_node(SdsTypeHeader *source);
extern char str_invalid_operand_to_take_address_o[];
SdsExpression *__cdecl take_address(int operand_address);

SdsExpression *__cdecl take_address(int operand_address)
{
  int left_term;
  int right_term;
  int variable_term;
  int base_kind;
  int address_expression;

  base_kind = type_base_code((unsigned char *)operand_address);
  if ( base_kind == 11 )
  {
    ccm_raw_template_message(str_cannot_take_address_of_field);
    return (SdsExpression *)make_int_constant(0);
  }
  if ( *(unsigned char *)(operand_address + 10) == 19 )
  {
    address_expression = *(unsigned int *)(operand_address + 28);
    if ( *(unsigned char *)(address_expression + 10) == 9 || compiler_options.dialect && (*(unsigned char *)(address_expression + 10) == 12 || *(unsigned char *)(address_expression + 10) == 13) )
    {
      if ( *(unsigned char *)(address_expression + 10) == 9 && (*(unsigned char *)(*(unsigned int *)(address_expression + 28) + 9) & 8) != 0 )
      {
        if ( !compiler_options.dialect )
        {
report_address_of_register:
          ccm_raw_template_message(str_cannot_take_address_of_register);
          return (SdsExpression *)make_int_constant(0);
        }
        *(unsigned int *)(*(unsigned int *)(address_expression + 28) + 8) &= ~0x800u;
      }
      if ( compiler_options.dialect )
        cxx_note_addressed_symbol((SdsExpression *)address_expression, 0);
      else
        *(unsigned int *)(*(unsigned int *)(address_expression + 28) + 8) |= 0x400u;
    }
    else if ( *(unsigned char *)(address_expression + 10) == 72 )
    {
      left_term = *(unsigned int *)(address_expression + 28);
      right_term = *(unsigned int *)(address_expression + 32);
      variable_term = 0;
      if ( *(unsigned char *)(left_term + 10) == 9 && *(unsigned char *)(right_term + 10) == 8 )
      {
        variable_term = *(unsigned int *)(address_expression + 28);
      }
      else if ( *(unsigned char *)(right_term + 10) == 9 && *(unsigned char *)(left_term + 10) == 8 )
      {
        variable_term = *(unsigned int *)(address_expression + 32);
      }
      if ( variable_term )
      {
        if ( (*(unsigned char *)(*(unsigned int *)(variable_term + 28) + 9) & 8) != 0 )
        {
          if ( !compiler_options.dialect )
            goto report_address_of_register;
          *(unsigned int *)(*(unsigned int *)(variable_term + 28) + 8) &= ~0x800u;
        }
        if ( compiler_options.dialect )
          cxx_note_addressed_symbol((SdsExpression *)variable_term, 0);
        else
          *(unsigned int *)(*(unsigned int *)(variable_term + 28) + 8) |= 0x400u;
      }
    }
    return (SdsExpression *)address_expression;
  }
  else if ( ((backend_opcode_class_flags[*(char *)(operand_address + 10)] & EXPR_CLASS_CALL) != 0 || *(unsigned char *)(operand_address + 10) == 96 || *(unsigned char *)(operand_address + 10) == 97)
         && base_kind == 10
         || compiler_options.dialect && cxx_note_addressed_symbol((SdsExpression *)operand_address, 1) )
  {
    return make_address_node((SdsTypeHeader *)operand_address);
  }
  else
  {
    ccm_raw_template_message(str_invalid_operand_to_take_address_o);
    return (SdsExpression *)make_int_constant(0);
  }
}
