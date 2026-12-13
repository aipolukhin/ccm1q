/* Computes corresponding subobject addresses for a copy and dispatches to the scalar or vector copy builder. */
#include "compiler_abi.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);
extern int __cdecl ccm_template_error(char *Source);
extern char str_cpysub[];
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern char str_cpysub_2[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl cxx_copy_stable_object_expression(int);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern SdsExpression *__cdecl cxx_build_vector_copy(SdsExpression *destination_object, SdsExpression *source_object, SdsTypeHeader *type_header, int assignment_operation);
extern SdsExpression *__cdecl cxx_call_or_synthesize_copy(SdsExpression *destination_object, SdsExpression *source_object, SdsTypeHeader *type_header, unsigned int copy_flags, int assignment_operation, int access_checked);
extern int __cdecl base_type_is_array(SdsTypeHeader *);
int __cdecl cxx_build_subobject_copy(SdsTypeHeader *source, SdsExpression *first, SdsSymbol *subobject_record, SdsSymbol *base_record, int copy_flags, int assignment_operation);

int __cdecl cxx_build_subobject_copy(
        SdsTypeHeader *source,
        SdsExpression *first,
        SdsSymbol *subobject_record,
        SdsSymbol *base_record,
        int copy_flags,
        int assignment_operation)
{
  unsigned int virtual_base_class;
  SdsTypeDescriptor *object_class;
  SdsExpression *stable_destination_object;
  int source_object_address;
  SdsExpression *stable_source_object_address;
  SdsExpression *source_subobject_address;
  SdsExpression *stable_destination_pointer;
  SdsExpression *offset_argument_pair;
  SdsExpression *destination_virtual_base_pointer;
  SdsExpression *stable_destination_base;
  int source_base_address;
  SdsExpression *stable_source_base_address;
  SdsExpression *source_virtual_base_pointer_slot;
  SdsExpression *source_virtual_base_pointer;
  SdsExpression *source_virtual_base_address;
  unsigned int destination_member_offset;
  unsigned int source_member_offset;
  unsigned int destination_virtual_pointer_offset;
  unsigned int destination_virtual_base_offset;
  unsigned int source_virtual_pointer_offset;
  int virtual_pointer_offset;
  int access_checked;
  int base_access;
  int ambiguous_base;
  SdsTypeHeader offset_type;
  SdsTypeHeader destination;
  SdsSymbol *derived_class;
  unsigned int byte_offset;
  int fixed_offset;
  SdsExpression *destination_subobject;
  SdsExpression *source_subobject;

  access_checked = 0;
  ccm_header_base_step(source, &destination);
  if ( subobject_record )
  {
    byte_offset = subobject_record->payload;
    if ( !lib_strcmp(subobject_record->name, str_vbas) )
    {
      access_checked = 1;
      derived_class = (SdsSymbol *)complete_struct_descriptor(&destination);
      virtual_base_class = ccm_function_descriptor(&subobject_record->type_header);
      base_record = cxx_resolve_accessible_base_path((int)virtual_base_class, derived_class, &ambiguous_base, &base_access);
      if ( !base_record || cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset) == -1 )
        ccm_template_error(str_cpysub);
    }
  }
  else
  {
    object_class = complete_struct_descriptor(&destination);
    byte_offset = cxx_base_offset((SdsSymbol *)object_class, base_record, &fixed_offset, 0);
    if ( byte_offset == -1 )
      ccm_template_error(str_cpysub_2);
    subobject_record = base_record;
    base_record = 0;
  }
  copy_words8(&destination, &subobject_record->type_header.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, 192, 3);
  if ( base_record )
  {
    make_pointer_type(&destination, &offset_type);
    if ( assignment_operation )
    {
      destination_virtual_pointer_offset = virtual_pointer_offset;
      stable_destination_pointer = (SdsExpression *)cxx_copy_stable_object_expression(source);
      offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(stable_destination_pointer, destination_virtual_pointer_offset, &offset_type);
      destination_virtual_base_pointer = make_indirection(offset_argument_pair);
      destination_subobject = (SdsExpression *)cxx_make_offset_argument_pair(destination_virtual_base_pointer, fixed_offset, &destination);
    }
    else
    {
      destination_virtual_base_offset = byte_offset;
      stable_destination_base = (SdsExpression *)cxx_copy_stable_object_expression(source);
      destination_subobject = (SdsExpression *)cxx_make_offset_argument_pair(stable_destination_base, destination_virtual_base_offset, &destination);
    }
    source_virtual_pointer_offset = virtual_pointer_offset;
    source_base_address = (int)cxx_member_address((SdsExpression *)&first->type_header);
    stable_source_base_address = (SdsExpression *)cxx_copy_stable_object_expression(source_base_address);
    source_virtual_base_pointer_slot = (SdsExpression *)cxx_make_offset_argument_pair(stable_source_base_address, source_virtual_pointer_offset, &offset_type);
    source_virtual_base_pointer = make_indirection(source_virtual_base_pointer_slot);
    source_virtual_base_address = (SdsExpression *)cxx_make_offset_argument_pair(source_virtual_base_pointer, fixed_offset, &destination);
    source_subobject = make_indirection(source_virtual_base_address);
  }
  else
  {
    destination_member_offset = byte_offset;
    stable_destination_object = (SdsExpression *)cxx_copy_stable_object_expression(source);
    destination_subobject = (SdsExpression *)cxx_make_offset_argument_pair(stable_destination_object, destination_member_offset, &destination);
    source_member_offset = byte_offset;
    source_object_address = (int)cxx_member_address((SdsExpression *)&first->type_header);
    stable_source_object_address = (SdsExpression *)cxx_copy_stable_object_expression(source_object_address);
    source_subobject_address = (SdsExpression *)cxx_make_offset_argument_pair(stable_source_object_address, source_member_offset, &destination);
    source_subobject = make_indirection(source_subobject_address);
  }
  if ( base_type_is_array(&destination) )
    return (int)cxx_build_vector_copy(destination_subobject, source_subobject, &destination, assignment_operation);
  else
    return (int)cxx_call_or_synthesize_copy(destination_subobject, source_subobject, &destination, copy_flags, assignment_operation, access_checked);
}
