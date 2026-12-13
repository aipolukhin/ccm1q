#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl ccm_header_base_step(int, int);
extern unsigned int __cdecl make_unary_node(char, unsigned char *, unsigned char *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_access_zero_sized_object[];
extern int __cdecl make_int_constant(int);
extern int __cdecl ccm_derivation_kind(int);
extern unsigned int __cdecl is_struct_or_union_type(unsigned char *);
extern int __cdecl sizeof_units(unsigned char *);
extern char str_need_pointer_operand_for_o_3[];
extern int __cdecl header_is_pointer(int);
int __cdecl make_indirection(unsigned char *operand);

int __cdecl make_indirection(unsigned char *operand)
{
  unsigned char pointee_type[8];
  unsigned char *pointer_header;
  unsigned char *pointer_operand;

  pointer_operand = decay_operand(operand);
  pointer_header = pointer_operand;
  if ( header_is_pointer((int)pointer_operand) )
  {
    ccm_header_base_step((int)pointer_header, (int)pointee_type);
    if ( ccm_derivation_kind((int)pointee_type) || compiler_options.dialect && is_struct_or_union_type(pointee_type) || sizeof_units(pointee_type) )
    {
      return make_unary_node(EXPR_INDIRECTION, pointer_operand, pointee_type);
    }
    else
    {
      ccm_raw_template_message(str_cannot_access_zero_sized_object);
      return make_int_constant(0);
    }
  }
  else
  {
    ccm_raw_template_message(str_need_pointer_operand_for_o_3);
    return make_int_constant(0);
  }
}
