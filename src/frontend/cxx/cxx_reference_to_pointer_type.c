/* Copies the derivation table and toggles the pointer and reference kind bits in the leading derivation. */
#include "cxx_record_types.h"
#include "type_queries.h"
#include "record_copy.h"

void cxx_reference_to_pointer_type(const SdsTypeHeader *source_type, SdsTypeHeader *destination_type)
{
  int derivation_kind;
  SdsTypeHeader type_header;

  copy_type_header(&type_header, source_type);
  copy_type_derivations(&type_header, destination_type, 0);
  derivation_kind = ccm_derivation_kind(&type_header);
  set_derivation(destination_type, 0, derivation_kind ^ (SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE), 0);
}
