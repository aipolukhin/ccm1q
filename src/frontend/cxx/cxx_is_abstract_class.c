/* Prepares a copy of the input type and tests the abstract marker on an underived class descriptor. */
#include "compiler_abi.h"
#include "record_copy.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
int cxx_is_abstract_class(SdsTypeHeader *input_type, int normalize_type)
{
  SdsTypeHeader inspected_type;

  if ( normalize_type )
    ccm_header_base_step(input_type, &inspected_type);
  else
    copy_type_header(&inspected_type, (const unsigned int *)input_type);
  if ( inspected_type.derivation_count || (inspected_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_STRUCT )
    return false;

  SdsTypeDescriptor *class_descriptor = struct_descriptor(&inspected_type);
  return (class_descriptor->class_flags & SDS_TYPE_CLASS_ABSTRACT) != 0;
}
