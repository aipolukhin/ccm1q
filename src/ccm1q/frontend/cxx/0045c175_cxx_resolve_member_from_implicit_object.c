/* 0045c175 cxx_resolve_member_from_implicit_object (READ: IDA. Resolves a member reference in the current class context and builds the implicit object operand or records the method call state.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_mptrthis[] __asm__("s_mptrthis_004a83dc");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int cxx_call_object_flags __asm__("DAT_004bd6c8");
extern int cxx_call_object __asm__("DAT_004bd6c4");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner) __asm__("FUN_0045bf99");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNodeCandidate *__cdecl cxx_adjust_member_object(SdsNodeCandidate *, unsigned int *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0045b736");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_00485e81");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_no_object_for_member[] __asm__("s_no_object_for_member_'%s'_004a80c0");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
SdsNodeCandidate *__cdecl cxx_resolve_member_from_implicit_object(SdsNodeCandidate *operand) __asm__("FUN_0045c175");

SdsNodeCandidate *__cdecl cxx_resolve_member_from_implicit_object(SdsNodeCandidate *operand)
{
  SdsNodeCandidate *this_reference;
  SdsTypeHeaderCandidate *inherited_path;
  int access_out;
  SdsNominalRecordCandidate *member_or_this_record;
  SdsTypeHeaderCandidate *path_out;
  SdsNodeCandidate *object_address;
  SdsTypeHeaderCandidate method_type;
  int ambiguous_out;
  SdsTypeHeaderCandidate replacement_type;
  SdsNominalRecordCandidate *class_record;
  unsigned int byte_offset;
  SdsNominalRecordCandidate *member_out;

  SdsTypeHeaderCandidate *destination = &operand->type_header;
  member_or_this_record = (SdsNominalRecordCandidate *)operand->value_or_left_1c;
  lib_strcpy(&identifier_text, member_or_this_record->name_prefix_30);
  class_record = (SdsNominalRecordCandidate *)struct_descriptor(destination);
  if ( cxx_find_member_in_class(class_record, &member_out, &path_out, &access_out, 0) < 0
    || member_or_this_record != member_out )
  {
    ccm_template_error(str_mptrthis);
  }
  inherited_path = nullptr;
  if ( cxx_class_depth.depth
    && (cxx_current_class == class_record
     || (inherited_path = (SdsTypeHeaderCandidate *)cxx_resolve_accessible_base_path(
                                                          (int)class_record,
                                                          cxx_current_class,
                                                          &ambiguous_out,
                                                          &access_out)) != nullptr)
    && (member_or_this_record = (SdsNominalRecordCandidate *)cxx_this_symbol()) != nullptr )
  {
    if ( inherited_path && ambiguous_out )
      cxx_report_ambiguous_lookup((int)cxx_current_class, (int)inherited_path, (int)class_record);
    if ( !path_out )
      path_out = inherited_path;
    this_reference = make_variable_node((int)member_or_this_record);
    object_address = make_indirection(this_reference);
    if ( header_is_function(&member_out->type_header_18) )
    {
      cxx_call_object_flags = (int)path_out;
      cxx_call_object = (int)object_address;
      make_pointer_type(&member_out->type_header_18, &method_type);
      cxx_bind_member_function(&method_type, &replacement_type, class_record);
      ccm_header_base_step(&replacement_type, destination);
      return operand;
    }
    else
    {
      byte_offset = *(_DWORD *)&member_out->flags_04;
      if ( path_out )
        object_address = (SdsNodeCandidate *)cxx_adjust_member_object(
                                      object_address,
                                      &byte_offset,
                                      cxx_current_class,
                                      (SdsNominalRecordCandidate *)path_out);
      copy_words8(&replacement_type, &member_out->type_header_18.kind_qualifiers);
      ccm_header_base_step(&member_or_this_record->type_header_18, &method_type);
      if ( ccm_qualifier_test(&method_type, 0x40u, 1u) )
        add_type_qualifier(&replacement_type, 64, 1);
      if ( ccm_qualifier_test(&method_type, 0x80u, 2u) )
        add_type_qualifier(&replacement_type, 128, 2);
      return (SdsNodeCandidate *)cxx_make_offset_argument_pair(object_address, byte_offset, &replacement_type);
    }
  }
  else if ( header_is_function(&member_out->type_header_18) )
  {
    cxx_call_object = 0;
    cxx_call_object_flags = (int)path_out;
    make_pointer_type(&member_out->type_header_18, &method_type);
    cxx_bind_member_function(&method_type, &replacement_type, class_record);
    ccm_header_base_step(&replacement_type, destination);
    return operand;
  }
  else
  {
    report_error_with_text(str_no_object_for_member, (int)member_out->name_prefix_30);
    return make_int_constant(0);
  }
}
