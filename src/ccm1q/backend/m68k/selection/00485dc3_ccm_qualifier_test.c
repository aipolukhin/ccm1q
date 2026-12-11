/* 00485dc3 ccm_qualifier_test (READ: past arrays: no derivation the qualifiers meeting a mask, kind 2 0, else the kind meeting a mask (ispvol: 128, 2)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");

int __cdecl ccm_qualifier_test(
        SdsTypeHeaderCandidate *type_header,
        unsigned int qualifier_mask,
        unsigned int derived_kind_mask)
{
  SdsTypeHeaderCandidate destination; // [esp+10h] [ebp-Ch] BYREF
  int derivation_kind; // [esp+18h] [ebp-4h]

  derivation_kind = ccm_derivation_kind(type_header);
  if ( !derivation_kind )
    return (type_header->kind_qualifiers & qualifier_mask) != 0;
  if ( derivation_kind == 2 )
    return 0;
  if ( derivation_kind != 3 )
    return (derivation_kind & derived_kind_mask) != 0;
  ccm_header_base_step(type_header, &destination);
  return ccm_qualifier_test(&destination, qualifier_mask, derived_kind_mask);
}
