/* Unwraps all array derivations and tests the resulting element type for construction. */
#include "compiler_abi.h"
#include "cxx_record_types.h"
#include "type_queries.h"
#include "record_copy.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int cxx_is_constructed_aggregate(SdsTypeHeader *type);
int cxx_is_array_of_constructed_type(SdsTypeHeader *type_header)
{
  SdsTypeHeader source;

  if ( ccm_derivation_kind(type_header) != 3 )
    return 0;
  copy_type_header(&source, (const unsigned int *)type_header);
  do
    ccm_header_base_step(&source, &source);
  while ( ccm_derivation_kind(&source) == 3 );
  return cxx_is_constructed_aggregate(&source);
}
