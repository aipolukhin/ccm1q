/* 0042f862 cxx_underlying_class_descriptor (READ: IDA. Unwraps kind-3 derivations and resolves the underlying class descriptor.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");

SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type)
{
  SdsTypeHeaderCandidate type_header;

  copy_words8(&type_header, original_type);
  while ( ccm_derivation_kind(&type_header) == 3 )
    ccm_header_base_step(&type_header, &type_header);
  return struct_descriptor(&type_header);
}
