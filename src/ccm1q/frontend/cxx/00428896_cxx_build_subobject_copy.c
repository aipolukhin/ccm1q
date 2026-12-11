/* 00428896 cxx_build_subobject_copy (READ: IDA. Computes corresponding subobject addresses for a copy and dispatches to the scalar or vector copy builder.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_cpysub[] __asm__("s_cpysub_004a50ec");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern char str_cpysub_004a50f4[] __asm__("s_cpysub_004a50f4");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern _DWORD __cdecl cxx_copy_stable_object_expression(int) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl cxx_build_vector_copy(SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, SdsTypeHeaderCandidate *type_header, int assignment_operation) __asm__("FUN_00428b78");
extern SdsNodeCandidate *__cdecl cxx_call_or_synthesize_copy(SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, SdsTypeHeaderCandidate *type_header, unsigned int copy_flags, int assignment_operation, int access_checked) __asm__("FUN_00428dcf");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
int __cdecl cxx_build_subobject_copy(SdsTypeHeaderCandidate *source, SdsNodeCandidate *first, SdsNominalRecordCandidate *subobject_record, SdsNominalRecordCandidate *base_record, int copy_flags, int assignment_operation) __asm__("FUN_00428896");

int __cdecl cxx_build_subobject_copy(
        SdsTypeHeaderCandidate *source,
        SdsNodeCandidate *first,
        SdsNominalRecordCandidate *subobject_record,
        SdsNominalRecordCandidate *base_record,
        int copy_flags,
        int assignment_operation)
{
  unsigned int virtual_base_class;
  SdsTypeDescriptorCandidate *object_class;
  SdsNodeCandidate *stable_destination_object;
  int source_object_address;
  SdsNodeCandidate *stable_source_object_address;
  SdsNodeCandidate *source_subobject_address;
  SdsNodeCandidate *stable_destination_pointer;
  SdsNodeCandidate *offset_argument_pair;
  SdsNodeCandidate *destination_virtual_base_pointer;
  SdsNodeCandidate *stable_destination_base;
  int source_base_address;
  SdsNodeCandidate *stable_source_base_address;
  SdsNodeCandidate *source_virtual_base_pointer_slot;
  SdsNodeCandidate *source_virtual_base_pointer;
  SdsNodeCandidate *source_virtual_base_address;
  unsigned int destination_member_offset;
  unsigned int source_member_offset;
  unsigned int destination_virtual_pointer_offset;
  unsigned int destination_virtual_base_offset;
  unsigned int source_virtual_pointer_offset;
  int virtual_pointer_offset;
  int access_checked;
  int base_access;
  int ambiguous_base;
  SdsTypeHeaderCandidate offset_type;
  SdsTypeHeaderCandidate destination;
  SdsNominalRecordCandidate *derived_class;
  unsigned int byte_offset;
  int fixed_offset;
  SdsNodeCandidate *destination_subobject;
  SdsNodeCandidate *source_subobject;

  access_checked = 0;
  ccm_header_base_step(source, &destination);
  if ( subobject_record )
  {
    byte_offset = *(_DWORD *)&subobject_record->flags_04;
    if ( !lib_strcmp(subobject_record->name_prefix_30, str_vbas) )
    {
      access_checked = 1;
      derived_class = (SdsNominalRecordCandidate *)complete_struct_descriptor(&destination);
      virtual_base_class = ccm_function_descriptor(&subobject_record->type_header_18);
      base_record = cxx_resolve_accessible_base_path((int)virtual_base_class, derived_class, &ambiguous_base, &base_access);
      if ( !base_record || cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset) == -1 )
        ccm_template_error(str_cpysub);
    }
  }
  else
  {
    object_class = complete_struct_descriptor(&destination);
    byte_offset = cxx_base_offset((SdsNominalRecordCandidate *)object_class, base_record, &fixed_offset, nullptr);
    if ( byte_offset == -1 )
      ccm_template_error(str_cpysub_004a50f4);
    subobject_record = base_record;
    base_record = nullptr;
  }
  copy_words8(&destination, &subobject_record->type_header_18.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, 192, 3);
  if ( base_record )
  {
    make_pointer_type(&destination, &offset_type);
    if ( assignment_operation )
    {
      destination_virtual_pointer_offset = virtual_pointer_offset;
      stable_destination_pointer = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source);
      offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_destination_pointer, destination_virtual_pointer_offset, &offset_type);
      destination_virtual_base_pointer = make_indirection(offset_argument_pair);
      destination_subobject = (SdsNodeCandidate *)cxx_make_offset_argument_pair(destination_virtual_base_pointer, fixed_offset, &destination);
    }
    else
    {
      destination_virtual_base_offset = byte_offset;
      stable_destination_base = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source);
      destination_subobject = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_destination_base, destination_virtual_base_offset, &destination);
    }
    source_virtual_pointer_offset = virtual_pointer_offset;
    source_base_address = (int)cxx_member_address((SdsNodeCandidate *)&first->type_header);
    stable_source_base_address = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source_base_address);
    source_virtual_base_pointer_slot = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_source_base_address, source_virtual_pointer_offset, &offset_type);
    source_virtual_base_pointer = make_indirection(source_virtual_base_pointer_slot);
    source_virtual_base_address = (SdsNodeCandidate *)cxx_make_offset_argument_pair(source_virtual_base_pointer, fixed_offset, &destination);
    source_subobject = make_indirection(source_virtual_base_address);
  }
  else
  {
    destination_member_offset = byte_offset;
    stable_destination_object = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source);
    destination_subobject = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_destination_object, destination_member_offset, &destination);
    source_member_offset = byte_offset;
    source_object_address = (int)cxx_member_address((SdsNodeCandidate *)&first->type_header);
    stable_source_object_address = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source_object_address);
    source_subobject_address = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_source_object_address, source_member_offset, &destination);
    source_subobject = make_indirection(source_subobject_address);
  }
  if ( type_base_code_is_768(&destination) )
    return (int)cxx_build_vector_copy(destination_subobject, source_subobject, &destination, assignment_operation);
  else
    return (int)cxx_call_or_synthesize_copy(destination_subobject, source_subobject, &destination, copy_flags, assignment_operation, access_checked);
}
