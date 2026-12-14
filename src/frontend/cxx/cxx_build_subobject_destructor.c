/* Resolves the subobject offset and selects the scalar or vector destructor expression. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "cxx_record_types.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "record_copy.h"
#include "compiler_operators.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
int cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern char str_dtsubo[];
SdsExpression *cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);

SdsExpression *cxx_build_subobject_destructor(
        SdsExpression *object,
        SdsSymbol *member_record,
        SdsSymbol *base_record,
        unsigned int destructor_flags,
        unsigned int *cleanup_flags,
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

  if ( member_record )
  {
    byte_offset = member_record->payload;
  }
  else
  {
    ccm_header_base_step(&object->type_header, &destination);
    object_class = complete_struct_descriptor(&destination);
    byte_offset = cxx_base_offset((SdsSymbol *)object_class, base_record, &fixed_offset, 0);
    if ( byte_offset == -1 )
      report_internal_error(str_dtsubo);
    member_record = base_record;
  }
  copy_type_header(&destination, &member_record->type_header);
  if ( ccm_qualifier_test(&destination, CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE,
                         SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE) )
    clear_qualifiers(&destination, CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE,
                         SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE);
  subobject_offset = byte_offset;
  stable_object = cxx_copy_stable_object_expression(object);
  offset_argument_pair = cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  copy_type_header(&subobject_pointer_type, &offset_argument_pair->type_header);
  if ( !cleanup_flags && object->opcode != EXPR_VARIABLE )
  {
    null_subobject = make_typed_constant(0, &subobject_pointer_type);
    selected_subobject = offset_argument_pair;
    condition_object = cxx_copy_stable_object_expression(object);
    offset_argument_pair = make_conditional(condition_object, selected_subobject, null_subobject);
  }
  if ( base_type_is_array(&destination) )
    return cxx_build_vector_destructor(offset_argument_pair, &destination, 0);
  else
    return cxx_call_or_synthesize_destructor(offset_argument_pair, &destination, destructor_flags, call_existing_destructor, cleanup_flags);
}
