/* Unwraps all array derivations and tests the resulting element type for construction. */
#include "compiler_abi.h"

int ccm_derivation_kind(SdsTypeHeader *type_header);
unsigned int copy_words8(unsigned int *, const unsigned int *);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int cxx_is_constructed_aggregate(SdsTypeHeader *type);
int cxx_is_array_of_constructed_type(SdsTypeHeader *type_header)
{
  SdsTypeHeader source;

  if ( ccm_derivation_kind(type_header) != 3 )
    return 0;
  copy_words8((unsigned int *)&source, (const unsigned int *)type_header);
  do
    ccm_header_base_step(&source, &source);
  while ( ccm_derivation_kind(&source) == 3 );
  return cxx_is_constructed_aggregate(&source);
}
