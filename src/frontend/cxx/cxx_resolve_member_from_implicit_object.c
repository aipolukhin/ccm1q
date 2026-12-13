/* Resolves a member reference in the current class context and builds the implicit object operand or records the method call state. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_mptrthis[];
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern SdsSymbol *cxx_current_class;
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int cxx_call_object_flags;
extern int cxx_call_object;
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl cxx_adjust_member_object(SdsExpression *, unsigned int *, SdsSymbol *, SdsSymbol *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *type_header, char, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_no_object_for_member[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);
extern SdsSymbol *__cdecl cxx_this_symbol(void);
SdsExpression *__cdecl cxx_resolve_member_from_implicit_object(SdsExpression *operand);

SdsExpression *__cdecl cxx_resolve_member_from_implicit_object(SdsExpression *operand)
{
  SdsExpression *this_reference;
  SdsTypeHeader *inherited_path;
  int access_out;
  SdsSymbol *member_or_this_record;
  SdsTypeHeader *path_out;
  SdsExpression *object_address;
  SdsTypeHeader method_type;
  int ambiguous_out;
  SdsTypeHeader replacement_type;
  SdsSymbol *class_record;
  unsigned int byte_offset;
  SdsSymbol *member_out;

  SdsTypeHeader *destination = &operand->type_header;
  member_or_this_record = (SdsSymbol *)operand->value_or_left;
  lib_strcpy(&identifier_text, member_or_this_record->name);
  class_record = (SdsSymbol *)struct_descriptor(destination);
  if ( cxx_find_member_in_class(class_record, &member_out, &path_out, &access_out, 0) < 0
    || member_or_this_record != member_out )
  {
    ccm_template_error(str_mptrthis);
  }
  inherited_path = 0;
  if ( cxx_class_depth.depth
    && (cxx_current_class == class_record
     || (inherited_path = (SdsTypeHeader *)cxx_resolve_accessible_base_path(
                                                          (int)class_record,
                                                          cxx_current_class,
                                                          &ambiguous_out,
                                                          &access_out)) != 0)
    && (member_or_this_record = (SdsSymbol *)cxx_this_symbol()) != 0 )
  {
    if ( inherited_path && ambiguous_out )
      cxx_report_ambiguous_lookup((int)cxx_current_class, (int)inherited_path, (int)class_record);
    if ( !path_out )
      path_out = inherited_path;
    this_reference = make_variable_node((int)member_or_this_record);
    object_address = make_indirection(this_reference);
    if ( header_is_function(&member_out->type_header) )
    {
      cxx_call_object_flags = (int)path_out;
      cxx_call_object = (int)object_address;
      make_pointer_type(&member_out->type_header, &method_type);
      cxx_bind_member_function(&method_type, &replacement_type, class_record);
      ccm_header_base_step(&replacement_type, destination);
      return operand;
    }
    else
    {
      byte_offset = member_out->payload;
      if ( path_out )
        object_address = (SdsExpression *)cxx_adjust_member_object(
                                      object_address,
                                      &byte_offset,
                                      cxx_current_class,
                                      (SdsSymbol *)path_out);
      copy_words8(&replacement_type, &member_out->type_header.kind_qualifiers);
      ccm_header_base_step(&member_or_this_record->type_header, &method_type);
      if ( ccm_qualifier_test(&method_type, 0x40u, 1u) )
        add_type_qualifier(&replacement_type, 64, 1);
      if ( ccm_qualifier_test(&method_type, 0x80u, 2u) )
        add_type_qualifier(&replacement_type, 128, 2);
      return (SdsExpression *)cxx_make_offset_argument_pair(object_address, byte_offset, &replacement_type);
    }
  }
  else if ( header_is_function(&member_out->type_header) )
  {
    cxx_call_object = 0;
    cxx_call_object_flags = (int)path_out;
    make_pointer_type(&member_out->type_header, &method_type);
    cxx_bind_member_function(&method_type, &replacement_type, class_record);
    ccm_header_base_step(&replacement_type, destination);
    return operand;
  }
  else
  {
    report_error_with_text(str_no_object_for_member, (int)member_out->name);
    return make_int_constant(0);
  }
}
