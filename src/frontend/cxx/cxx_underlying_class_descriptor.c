/* Unwrap array derivations before looking up the element class. */
#include "cxx_record_types.h"
#include "type_queries.h"
#include "record_copy.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *cxx_underlying_class_descriptor(const SdsTypeHeader *original_type)
{
  SdsTypeHeader type_header;

  copy_type_header(&type_header, original_type);
  while ( ccm_derivation_kind(&type_header) == SDS_DERIVATION_ARRAY )
    ccm_header_base_step(&type_header, &type_header);
  return struct_descriptor(&type_header);
}
