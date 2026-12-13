#include "compiler_abi.h"
#include "options_file.h"
extern void cxx_normalize_member_or_constant_operand(SdsExpression **);
extern int type_base_code(unsigned char *);
extern unsigned int take_address(unsigned char *);
extern int ccm_header_base_step(int, int);
extern unsigned int make_pointer_type(unsigned char *, unsigned char *);
unsigned char *decay_operand(unsigned char *operand)
{
  int base_code;
  unsigned char element_type[8];
  unsigned char *original_operand;

  if ( compiler_options.dialect )
    cxx_normalize_member_or_constant_operand((SdsExpression **)&operand);
  original_operand = operand;
  base_code = type_base_code(operand);
  if ( base_code == 768 || base_code == 512 )
  {
    operand = (unsigned char *)take_address(operand);
    if ( base_code == 768 )
    {
      ccm_header_base_step((int)operand, (int)element_type);
      ccm_header_base_step((int)element_type, (int)element_type);
      make_pointer_type(element_type, operand);
    }
  }
  return operand;
}
