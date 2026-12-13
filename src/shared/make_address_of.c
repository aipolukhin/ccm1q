#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

unsigned char *decay_operand(unsigned char *);
int ccm_raw_template_message(char *Source);
extern char str_need_pointer_operand_for_o[];
int make_int_constant(int);
int header_is_pointer(SdsTypeHeader *type_header);
extern char str_cannot_take_address_of_register[];
int cxx_note_addressed_symbol(SdsExpression *, int);
int make_address_of(unsigned char *operand)
{
  SdsExpression *address_operand = (SdsExpression *)decay_operand(operand);
  if ( !header_is_pointer(&address_operand->type_header) )
  {
    ccm_raw_template_message(str_need_pointer_operand_for_o);
    return make_int_constant(0);
  }
  if ( address_operand->opcode == EXPR_VARIABLE
    || compiler_options.dialect && (address_operand->opcode == EXPR_SYMBOL || address_operand->opcode == EXPR_PC_RELATIVE_SYMBOL) )
  {
    SdsSymbol *symbol = (SdsSymbol *)address_operand->value_or_left;
    if ( address_operand->opcode == EXPR_VARIABLE && (symbol->flags & SDS_SYMBOL_PREFER_REGISTER) != 0 )
    {
      if ( !compiler_options.dialect )
      {
        ccm_raw_template_message(str_cannot_take_address_of_register);
        return make_int_constant(0);
      }
      symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
    }
    if ( compiler_options.dialect )
      cxx_note_addressed_symbol(address_operand, 0);
    else
      symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
  }
  return (int)address_operand;
}
