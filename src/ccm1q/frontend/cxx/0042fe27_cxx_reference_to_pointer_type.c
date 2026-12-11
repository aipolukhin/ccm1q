/* 0042fe27 cxx_reference_to_pointer_type (READ: IDA. Copies the derivation table and toggles the pointer and reference kind bits in the leading derivation.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
int __cdecl cxx_reference_to_pointer_type(_DWORD *source_type, int destination_type) __asm__("FUN_0042fe27");

int __cdecl cxx_reference_to_pointer_type(_DWORD *source_type, int destination_type)
{
  int derivation_kind;
  SdsTypeHeaderCandidate type_header;

  copy_words8(&type_header, source_type);
  copy_type_derivations(&type_header, destination_type, 0);
  derivation_kind = ccm_derivation_kind(&type_header);
  return set_derivation(destination_type, 0, derivation_kind ^ 0xC, 0);
}
