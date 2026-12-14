#include "compiler_abi.h"
#include "type_queries.h"

SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header)
{
  SdsTypeDescriptor *descriptor;

  descriptor = type_derivation_record(type_header);
  if ( !descriptor->size && descriptor->alias_type.kind_qualifiers )
    return type_derivation_record(&descriptor->alias_type);
  return descriptor;
}
