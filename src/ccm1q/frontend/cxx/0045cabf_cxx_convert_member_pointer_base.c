/* 0045cabf cxx_convert_member_pointer_base (READ: IDA. Selects the member-pointer representation and adjustment for conversion between a base and a derived class.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_mptrcast[] __asm__("s_mptrcast_004a83e8");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");
extern SdsNodeCandidate *__cdecl cxx_build_member_pointer_conversion(SdsNodeCandidate *operand, SdsNominalRecordCandidate *source_class, SdsNominalRecordCandidate *target_class, unsigned int first_adjustment, unsigned int second_adjustment, int conversion_mode) __asm__("FUN_0045db35");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
SdsNodeCandidate *__cdecl cxx_convert_member_pointer_base(SdsNodeCandidate *operand, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int reverse_conversion) __asm__("FUN_0045cabf");

SdsNodeCandidate *__cdecl cxx_convert_member_pointer_base(
        SdsNodeCandidate *operand,
        SdsNominalRecordCandidate *derived_class,
        SdsNominalRecordCandidate *base_record,
        int reverse_conversion)
{
  int virtual_pointer_offset;
  int nonvirtual_offset;
  SdsTypeHeaderCandidate type_header;
  SdsNominalRecordCandidate *base_class;
  int fixed_offset;
  int derivation_kind;

  nonvirtual_offset = cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset);
  if ( nonvirtual_offset == -1 )
    ccm_template_error(str_mptrcast);
  base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_record->type_header_18);
  /* Virtual-base conversions use a different physical member-pointer layout. */
  if ( reverse_conversion )
  {
    if ( cxx_has_virtual_base(base_class) )
      return nullptr;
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
