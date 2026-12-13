/* Unwraps kind-3 derivations and resolves the underlying class descriptor. */
#include "compiler_abi.h"
extern int copy_words8(unsigned int *, unsigned int *);
extern void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int ccm_derivation_kind(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *cxx_underlying_class_descriptor(unsigned int *original_type)
{
  SdsTypeHeader type_header;

  copy_words8(&type_header, original_type);
  while ( ccm_derivation_kind(&type_header) == 3 )
    ccm_header_base_step(&type_header, &type_header);
  return struct_descriptor(&type_header);
}
