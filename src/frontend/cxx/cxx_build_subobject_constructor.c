/* Computes the address and type of a base or member subobject, then builds its construction expression. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "record_copy.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
int cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
int ccm_template_error(char *Source);
extern char str_ctdsub[];
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
unsigned int cxx_copy_stable_object_expression(SdsTypeHeader *);
ccm1q_expression_view *cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
unsigned int cxx_default_construct_array(SdsTypeHeader *, SdsTypeHeader *, unsigned int);
unsigned int cxx_call_or_synthesize_constructor(SdsTypeHeader *, SdsTypeHeader *type_header, int);
int base_type_is_array(SdsTypeHeader *);
int cxx_build_subobject_constructor(SdsTypeHeader *source, SdsSymbol *member_record, SdsSymbol *base_record, int constructor_mode);

int cxx_build_subobject_constructor(
        SdsTypeHeader *source,
        SdsSymbol *member_record,
        SdsSymbol *base_record,
        int constructor_mode)
{
  SdsTypeDescriptor *object_class;
  SdsExpression *stable_object;
  unsigned int subobject_offset;
  int fixed_offset;
  SdsTypeHeader destination;
  unsigned int byte_offset;
  SdsTypeHeader *subobject_argument;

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
      ccm_template_error(str_ctdsub);
    member_record = base_record;
  }
  copy_type_header(&destination, &member_record->type_header.kind_qualifiers);
  if ( ccm_qualifier_test(&destination, 0xC0u, 3u) )
    clear_qualifiers(&destination, CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE,
                         SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE);
  subobject_offset = byte_offset;
  stable_object = (SdsExpression *)cxx_copy_stable_object_expression(source);
  subobject_argument = (SdsTypeHeader *)cxx_make_offset_argument_pair(stable_object, subobject_offset, &destination);
  if ( base_type_is_array(&destination) )
    return cxx_default_construct_array(subobject_argument, &destination, 0);
  else
    return cxx_call_or_synthesize_constructor(subobject_argument, &destination, constructor_mode);
}
