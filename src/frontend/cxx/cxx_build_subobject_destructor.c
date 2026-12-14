/* Resolves the subobject offset and selects the scalar or vector destructor expression. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "record_copy.h"
#include "compiler_operators.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
int cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
int ccm_template_error(char *Source);
extern char str_dtsubo[];
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *cxx_copy_stable_object_expression(unsigned int *);
ccm1q_expression_view *cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
SdsExpression *make_typed_constant(unsigned int, unsigned int *);
SdsExpression *make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
unsigned int cxx_build_vector_destructor(SdsExpression *, SdsTypeHeader *type_header, unsigned int);
unsigned int cxx_call_or_synthesize_destructor(SdsExpression *, SdsTypeHeader *type_header, int, int, int);
int base_type_is_array(SdsTypeHeader *);
int cxx_build_subobject_destructor(SdsTypeHeader *source, SdsSymbol *member_record, SdsSymbol *base_record, int destructor_flags, int cleanup_flags, int call_existing_destructor);

int cxx_build_subobject_destructor(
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
  copy_type_header(&destination, &member_record->type_header.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE,
                         SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE);
  subobject_offset = byte_offset;
  stable_object = cxx_copy_stable_object_expression(source);
  offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  copy_type_header(&subobject_pointer_type, &offset_argument_pair->type_header);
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
