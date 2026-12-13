#include "compiler_abi.h"
#include "compiler_operators.h"
#include "options_file.h"
#include "symbol_kinds.h"

int type_base_code(unsigned char *);
int ccm_raw_template_message(char *source);
extern char str_cannot_take_address_of_field[];
int make_int_constant(int value);
extern char str_cannot_take_address_of_register[];
int cxx_note_addressed_symbol(SdsExpression *, int);
SdsExpression *make_address_node(SdsTypeHeader *);
extern char str_invalid_operand_to_take_address_o[];

SdsExpression *take_address(SdsExpression *operand)
{
  int base_kind = type_base_code(&operand->type_header.kind_qualifiers);

  if ( base_kind == CCM1Q_TYPE_KIND_BIT_FIELD )
  {
    ccm_raw_template_message(str_cannot_take_address_of_field);
    return (SdsExpression *)make_int_constant(0);
  }

  if ( operand->opcode == EXPR_INDIRECTION )
  {
    SdsExpression *address = (SdsExpression *)operand->value_or_left;
    SdsExpression *symbol_expression = 0;

    if ( address->opcode == EXPR_VARIABLE
      || (compiler_options.dialect
       && (address->opcode == EXPR_SYMBOL || address->opcode == EXPR_PC_RELATIVE_SYMBOL)) )
    {
      symbol_expression = address;
    }
    else if ( address->opcode == EXPR_ADD )
    {
      SdsExpression *left = (SdsExpression *)address->value_or_left;
      SdsExpression *right = (SdsExpression *)address->high_word_or_right;
      if ( left->opcode == EXPR_VARIABLE && right->opcode == EXPR_CONSTANT )
        symbol_expression = left;
      else if ( right->opcode == EXPR_VARIABLE && left->opcode == EXPR_CONSTANT )
        symbol_expression = right;
    }

    if ( symbol_expression )
    {
      SdsSymbol *symbol = (SdsSymbol *)symbol_expression->value_or_left;
      if ( symbol_expression->opcode == EXPR_VARIABLE && (symbol->flags & SDS_SYMBOL_PREFER_REGISTER) )
      {
        if ( !compiler_options.dialect )
        {
          ccm_raw_template_message(str_cannot_take_address_of_register);
          return (SdsExpression *)make_int_constant(0);
        }
        symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
      }

      if ( compiler_options.dialect )
        cxx_note_addressed_symbol(symbol_expression, 0);
      else
        symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
    }
    return address;
  }

  if ( (base_kind == CCM1Q_TYPE_KIND_STRUCT
     && ((backend_opcode_class_flags[(signed char)operand->opcode] & EXPR_CLASS_CALL)
      || operand->opcode == EXPR_CONDITIONAL || operand->opcode == EXPR_CONDITIONAL_EFFECTS))
    || (compiler_options.dialect && cxx_note_addressed_symbol(operand, 1)) )
    return make_address_node(&operand->type_header);

  ccm_raw_template_message(str_invalid_operand_to_take_address_o);
  return (SdsExpression *)make_int_constant(0);
}
