/* 0042f7f2 cxx_is_array_of_constructed_type (READ: IDA. Unwraps all array derivations and tests the resulting element type for construction.) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type) __asm__("FUN_0042f697");
int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");

int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header)
{
  SdsTypeHeaderCandidate source;

  if ( ccm_derivation_kind(type_header) != 3 )
    return 0;
  copy_words8((_DWORD *)&source, (const _DWORD *)type_header);
  do
    ccm_header_base_step(&source, &source);
  while ( ccm_derivation_kind(&source) == 3 );
  return cxx_is_constructed_aggregate(&source);
}
