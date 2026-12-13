/* Unwraps all array derivations and tests the resulting element type for construction. */
#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type);
int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);

int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header)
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
