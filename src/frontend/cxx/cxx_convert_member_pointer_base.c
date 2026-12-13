/* Selects the member-pointer representation and adjustment for conversion between a base and a derived class. */
#include "compiler_abi.h"
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern int __cdecl ccm_template_error(char *Source);
extern char str_mptrcast[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);
extern SdsExpression *__cdecl cxx_build_member_pointer_conversion(SdsExpression *operand, SdsSymbol *source_class, SdsSymbol *target_class, unsigned int first_adjustment, unsigned int second_adjustment, int conversion_mode);
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern int __cdecl set_derivation_at(int, int, int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
SdsExpression *__cdecl cxx_convert_member_pointer_base(SdsExpression *operand, SdsSymbol *derived_class, SdsSymbol *base_record, int reverse_conversion);

SdsExpression *__cdecl cxx_convert_member_pointer_base(
        SdsExpression *operand,
        SdsSymbol *derived_class,
        SdsSymbol *base_record,
        int reverse_conversion)
{
  int virtual_pointer_offset;
  int nonvirtual_offset;
  SdsTypeHeader type_header;
  SdsSymbol *base_class;
  int fixed_offset;
  int derivation_kind;

  nonvirtual_offset = cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset);
  if ( nonvirtual_offset == -1 )
    ccm_template_error(str_mptrcast);
  base_class = (SdsSymbol *)ccm_function_descriptor(&base_record->type_header);
  /* Virtual-base conversions use a different physical member-pointer layout. */
  if ( reverse_conversion )
  {
    if ( cxx_has_virtual_base(base_class) )
      return 0;
    if ( fixed_offset == -1 )
      return cxx_build_member_pointer_conversion(operand, derived_class, base_class, -nonvirtual_offset, 0, 0);
    else
      return cxx_build_member_pointer_conversion(operand, derived_class, base_class, 0, 0, 3);
  }
  else if ( cxx_has_virtual_base(base_class) )
  {
    if ( fixed_offset == -1 )
    {
      if ( !nonvirtual_offset )
        goto reuse_member_pointer;
      return cxx_build_member_pointer_conversion(operand, base_class, derived_class, nonvirtual_offset, nonvirtual_offset, 1);
    }
    else
    {
      return cxx_build_member_pointer_conversion(
                                         operand,
                                         base_class,
                                         derived_class,
                                         fixed_offset,
                                         virtual_pointer_offset,
                                         2);
    }
  }
  else if ( fixed_offset == -1 )
  {
    if ( !nonvirtual_offset )
    {
reuse_member_pointer:
      copy_type_derivations(&operand->type_header, (int)&type_header, 0);
      derivation_kind = ccm_derivation_kind(&type_header);
      set_derivation_at((int)&type_header, 0, derivation_kind, (int)derived_class);
      copy_words8(&operand->type_header.kind_qualifiers, &type_header.kind_qualifiers);
      return operand;
    }
    return cxx_build_member_pointer_conversion(operand, base_class, derived_class, nonvirtual_offset, 0, 0);
  }
  else
  {
    return cxx_build_member_pointer_conversion(
                                       operand,
                                       base_class,
                                       derived_class,
                                       fixed_offset,
                                       virtual_pointer_offset,
                                       0);
  }
}
