/* 0043c84f cxx_build_subobject_destructor (READ: IDA. Resolves the subobject offset and selects the scalar or vector destructor expression.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_dtsubo[] __asm__("s_dtsubo_004a657c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *a1) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
extern _DWORD __cdecl cxx_build_vector_destructor(SdsNodeCandidate *, SdsTypeHeaderCandidate *type_header, _DWORD) __asm__("FUN_0043c9cb");
extern _DWORD __cdecl cxx_call_or_synthesize_destructor(SdsNodeCandidate *, SdsTypeHeaderCandidate *type_header, int, int, int) __asm__("FUN_0043cb4b");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
int __cdecl cxx_build_subobject_destructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *member_record, SdsNominalRecordCandidate *base_record, int destructor_flags, int cleanup_flags, int call_existing_destructor) __asm__("FUN_0043c84f");

int __cdecl cxx_build_subobject_destructor(
        SdsTypeHeaderCandidate *source,
        SdsNominalRecordCandidate *member_record,
        SdsNominalRecordCandidate *base_record,
        int destructor_flags,
        int cleanup_flags,
        int call_existing_destructor)
{
  SdsTypeDescriptorCandidate *object_class;
  SdsNodeCandidate *stable_object;
  SdsNodeCandidate *condition_object;
  unsigned int subobject_offset;
  SdsNodeCandidate *selected_subobject;
  SdsNodeCandidate *null_subobject;
  int fixed_offset;
  SdsNodeCandidate *offset_argument_pair;
  SdsTypeHeaderCandidate destination;
  unsigned int byte_offset;
  SdsTypeHeaderCandidate subobject_pointer_type;
  const SdsNodeCandidate *object = (const SdsNodeCandidate *)source;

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
      ccm_template_error(str_dtsubo);
    member_record = base_record;
  }
  copy_words8(&destination, &member_record->type_header_18.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, 192, 3);
  subobject_offset = byte_offset;
  stable_object = cxx_copy_stable_object_expression(source);
  offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  copy_words8(&subobject_pointer_type, &offset_argument_pair->type_header);
  if ( !cleanup_flags && object->opcode != 9 )
  {
    null_subobject = make_typed_constant(0, &subobject_pointer_type);
    selected_subobject = offset_argument_pair;
    condition_object = cxx_copy_stable_object_expression(source);
    offset_argument_pair = make_conditional(condition_object, selected_subobject, null_subobject);
  }
  if ( type_base_code_is_768(&destination) )
    return cxx_build_vector_destructor(offset_argument_pair, &destination, 0);
  else
    return cxx_call_or_synthesize_destructor(offset_argument_pair, &destination, destructor_flags, call_existing_destructor, cleanup_flags);
}
