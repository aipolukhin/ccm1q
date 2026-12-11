/* 00426c96 cxx_class_has_constructor (READ: IDA. Checks for a constructor or virtual structure in the class, its bases and non-static object members. The original shares the traversal of 0041dbe8.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *) __asm__("FUN_004856d0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *) __asm__("FUN_0041d94f");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *) __asm__("FUN_0048c740");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_00486f3a");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *) __asm__("FUN_0042f647");
int __cdecl cxx_class_has_constructor(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_00426c96");

int __cdecl cxx_class_has_constructor(const SdsTypeHeaderCandidate *source_type)
{
  SdsTypeHeaderCandidate element_type;
  copy_words8((unsigned int *)&element_type, (const unsigned int *)source_type);
  while ( ccm_derivation_kind(&element_type) == 3 )
    ccm_header_base_step(&element_type, &element_type);
  if ( !is_struct_or_union_type(&element_type) )
    return 0;

  SdsNominalRecordCandidate *class_record = (SdsNominalRecordCandidate *)struct_descriptor(&element_type);
  if ( first_constructor_record(class_record) || cxx_find_virtual_base_list(class_record) || cxx_find_vtable_pointer(class_record) )
    return 1;
  for ( SdsNominalRecordCandidate *base = next_base_class_record(class_record); base; base = next_base_class_record(base) )
  {
    if ( cxx_class_has_constructor(&base->type_header_18) )
      return 1;
  }
  SdsNominalRecordCandidate *member = class_record;
  for ( ;; )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class_14 != 'b' )
      return 0;
    if ( (member->flags_08 & 0x02002000) == 0 && cxx_class_has_constructor(&member->type_header_18) )
      return 1;
  }
}
