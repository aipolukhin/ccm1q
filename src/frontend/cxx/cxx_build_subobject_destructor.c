/* Resolves the subobject offset and selects the scalar or vector destructor expression. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern int __cdecl ccm_template_error(char *Source);
extern char str_dtsubo[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
extern unsigned int __cdecl cxx_build_vector_destructor(SdsExpression *, SdsTypeHeader *type_header, unsigned int);
extern unsigned int __cdecl cxx_call_or_synthesize_destructor(SdsExpression *, SdsTypeHeader *type_header, int, int, int);
extern int __cdecl base_type_is_array(SdsTypeHeader *);
int __cdecl cxx_build_subobject_destructor(SdsTypeHeader *source, SdsSymbol *member_record, SdsSymbol *base_record, int destructor_flags, int cleanup_flags, int call_existing_destructor);

int __cdecl cxx_build_subobject_destructor(
        SdsTypeHeader *source,
        SdsSymbol *member_record,
        SdsSymbol *base_record,
        int destructor_flags,
        int cleanup_flags,
        int call_existing_destructor)
{
  SdsTypeDescriptor *object_class;
  SdsExpression *stable_object;
  SdsExpression *condition_object;
  unsigned int subobject_offset;
  SdsExpression *selected_subobject;
  SdsExpression *null_subobject;
  int fixed_offset;
  SdsExpression *offset_argument_pair;
  SdsTypeHeader destination;
  unsigned int byte_offset;
  SdsTypeHeader subobject_pointer_type;
  const SdsExpression *object = (const SdsExpression *)source;

  if ( member_record )
  {
    byte_offset = member_record->payload;
  }
  else
  {
    ccm_header_base_step(source, &destination);
    object_class = complete_struct_descriptor(&destination);
    byte_offset = cxx_base_offset((SdsSymbol *)object_class, base_record, &fixed_offset, 0);
    if ( byte_offset == -1 )
      ccm_template_error(str_dtsubo);
    member_record = base_record;
  }
  copy_words8(&destination, &member_record->type_header.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, 192, 3);
  subobject_offset = byte_offset;
  stable_object = cxx_copy_stable_object_expression(source);
  offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  copy_words8(&subobject_pointer_type, &offset_argument_pair->type_header);
  if ( !cleanup_flags && object->opcode != EXPR_VARIABLE )
  {
    null_subobject = make_typed_constant(0, &subobject_pointer_type);
    selected_subobject = offset_argument_pair;
    condition_object = cxx_copy_stable_object_expression(source);
    offset_argument_pair = make_conditional(condition_object, selected_subobject, null_subobject);
  }
  if ( base_type_is_array(&destination) )
    return cxx_build_vector_destructor(offset_argument_pair, &destination, 0);
  else
    return cxx_call_or_synthesize_destructor(offset_argument_pair, &destination, destructor_flags, call_existing_destructor, cleanup_flags);
}
