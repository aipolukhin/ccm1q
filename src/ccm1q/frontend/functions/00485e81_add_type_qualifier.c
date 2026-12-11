/* 00485e81 add_type_qualifier (READ: a qualifier on a type: the kind byte (no derivation) or the outermost pointer derivation's kind) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *, _DWORD) __asm__("FUN_00487b7f");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern unsigned int __cdecl derivation_payload_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_004857fe");
extern _DWORD __cdecl set_derivation_at(SdsTypeHeaderCandidate *, int, unsigned int, int) __asm__("FUN_0048587c");
SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char base_qualifier, int pointer_qualifier) __asm__("FUN_00485e81");

SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char base_qualifier, int pointer_qualifier)
{
  SdsTypeHeaderCandidate *result; // eax
  int derivation_payload; // eax
  int index; // [esp+Ch] [ebp-10h]
  SdsTypeHeaderCandidate saved_type; // [esp+10h] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate *derivation_kind_value; // [esp+18h] [ebp-4h]

  index = 0;
  for ( result = (SdsTypeHeaderCandidate *)derivation_kind_at(type_header, 0);
        ;
        result = (SdsTypeHeaderCandidate *)derivation_kind_at(type_header, index) )
  {
    derivation_kind_value = result;
    if ( !result )
    {
      type_header->kind_qualifiers |= base_qualifier;
      return type_header;
    }
    if ( derivation_kind_value == (SdsTypeHeaderCandidate *)2 )
      return result;
    if ( derivation_kind_value != (SdsTypeHeaderCandidate *)3 )
      break;
    ++index;
  }
  copy_words8(&saved_type, type_header);
  copy_type_derivations(&saved_type, type_header, 0);
  if ( ((unsigned __int8)derivation_kind_value & 0x10) == 0 )
    return (SdsTypeHeaderCandidate *)set_derivation((int)type_header, index, (unsigned int)derivation_kind_value | pointer_qualifier, 0);
  derivation_payload = derivation_payload_at(&saved_type, index);
  return (SdsTypeHeaderCandidate *)set_derivation_at(type_header, index, (unsigned int)derivation_kind_value | pointer_qualifier, derivation_payload);
}
