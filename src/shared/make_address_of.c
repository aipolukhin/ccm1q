#include "compiler_abi.h"
#include "options_file.h"
extern unsigned char *decay_operand(unsigned char *);
extern int ccm_raw_template_message(char *Source);
extern char str_need_pointer_operand_for_o[];
extern int make_int_constant(int);
extern int header_is_pointer(SdsTypeHeader *type_header);
extern char str_cannot_take_address_of_register[];
extern int cxx_note_addressed_symbol(SdsExpression *, int);
int make_address_of(unsigned char *operand)
{
  SdsTypeHeader *address_operand;

  address_operand = (SdsTypeHeader *)decay_operand(operand);
  if ( !header_is_pointer(address_operand) )
  {
    ccm_raw_template_message(str_need_pointer_operand_for_o);
    return make_int_constant(0);
  }
  if ( CCM1Q_LOW_U8(address_operand[1].derivation_index) == 9
    || compiler_options.dialect && (CCM1Q_LOW_U8(address_operand[1].derivation_index) == 12 || CCM1Q_LOW_U8(address_operand[1].derivation_index) == 13) )
  {
    if ( CCM1Q_LOW_U8(address_operand[1].derivation_index) == 9 && (address_operand[3].derivation_table[1].kind_or_flags & 0x800) != 0 )
    {
      if ( !compiler_options.dialect )
      {
        ccm_raw_template_message(str_cannot_take_address_of_register);
        return make_int_constant(0);
      }
      address_operand[3].derivation_table[1].kind_or_flags &= ~0x800u;
    }
    if ( compiler_options.dialect )
      cxx_note_addressed_symbol((SdsExpression *)address_operand, 0);
    else
      address_operand[3].derivation_table[1].kind_or_flags |= 0x400u;
  }
  return (int)address_operand;
}
