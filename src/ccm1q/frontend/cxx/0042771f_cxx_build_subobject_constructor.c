/* 0042771f cxx_build_subobject_constructor (READ: IDA. Computes the address and type of a base or member subobject, then builds its construction expression.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_ctdsub[] __asm__("s_ctdsub_004a5014");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsTypeHeaderCandidate *) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern _DWORD __cdecl cxx_default_construct_array(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, _DWORD) __asm__("FUN_0042783e");
extern _DWORD __cdecl cxx_call_or_synthesize_constructor(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_00427ba6");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
int __cdecl cxx_build_subobject_constructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *member_record, SdsNominalRecordCandidate *base_record, int constructor_mode) __asm__("FUN_0042771f");

int __cdecl cxx_build_subobject_constructor(
        SdsTypeHeaderCandidate *source,
        SdsNominalRecordCandidate *member_record,
        SdsNominalRecordCandidate *base_record,
        int constructor_mode)
{
  SdsTypeDescriptorCandidate *object_class;
  SdsNodeCandidate *stable_object;
  unsigned int subobject_offset;
  int fixed_offset;
  SdsTypeHeaderCandidate destination;
  unsigned int byte_offset;
  SdsTypeHeaderCandidate *subobject_argument;

  if ( member_record )
  {
    byte_offset = *(_DWORD *)&member_record->flags_04;
  }
  else
  {
    ccm_header_base_step(source, &destination);
    object_class = complete_struct_descriptor(&destination);
    byte_offset = cxx_base_offset((SdsNominalRecordCandidate *)object_class, base_record, &fixed_offset, nullptr);
    if ( byte_offset == -1 )
      ccm_template_error(str_ctdsub);
    member_record = base_record;
  }
  copy_words8(&destination, &member_record->type_header_18.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, 192, 3);
  subobject_offset = byte_offset;
  stable_object = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source);
  subobject_argument = (SdsTypeHeaderCandidate *)cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  if ( type_base_code_is_768(&destination) )
    return cxx_default_construct_array(subobject_argument, &destination, 0);
  else
    return cxx_call_or_synthesize_constructor(subobject_argument, &destination, constructor_mode);
}
