/* Copies the derivation table and toggles the pointer and reference kind bits in the leading derivation. */
#include "compiler_abi.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern int __cdecl set_derivation(int, int, int, int);
int __cdecl cxx_reference_to_pointer_type(unsigned int *source_type, int destination_type);

int __cdecl cxx_reference_to_pointer_type(unsigned int *source_type, int destination_type)
{
  int derivation_kind;
  SdsTypeHeader type_header;

  copy_words8(&type_header, source_type);
  copy_type_derivations(&type_header, destination_type, 0);
  derivation_kind = ccm_derivation_kind(&type_header);
  return set_derivation(destination_type, 0, derivation_kind ^ 0xC, 0);
}
