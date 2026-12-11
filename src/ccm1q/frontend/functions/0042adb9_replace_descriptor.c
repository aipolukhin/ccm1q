/* 0042adb9 replace_descriptor (READ: in each named symbol's (flag 0x40) type the function derivations (2, 16..19) and the tag base (9, 10, 12) whose descriptor is the old one get the new (set_derivation_at), walked by ccm_header_base_step) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern _DWORD __cdecl set_derivation_at(SdsTypeHeaderCandidate *, _DWORD, _DWORD, int) __asm__("FUN_0048587c");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
int *__cdecl replace_descriptor(int *symbols, int new_descriptor, int old_descriptor) __asm__("FUN_0042adb9");

int *__cdecl replace_descriptor(int *symbols, int new_descriptor, int old_descriptor)
{
  int *result; // eax
  SdsTypeHeaderCandidate type_header; // [esp+14h] [ebp-14h] BYREF
  unsigned int descriptor; // [esp+1Ch] [ebp-Ch]
  int step_kind; // [esp+20h] [ebp-8h]
  int *symbol; // [esp+24h] [ebp-4h]

  result = symbols;
  for ( symbol = symbols; symbol; symbol = (int *)*symbol )
  {
    if ( (symbol[2] & 0x40) != 0 )
    {
      copy_words8(&type_header, symbol + 6);
      while ( 1 )
      {
        step_kind = ccm_derivation_kind(&type_header);
        if ( !step_kind )
          break;
        if ( step_kind == 2 || step_kind >= 16 && step_kind <= 19 )
        {
          descriptor = ccm_function_descriptor(&type_header);
          if ( old_descriptor == descriptor )
            set_derivation_at(&type_header, 0, step_kind, new_descriptor);
        }
        ccm_header_base_step(&type_header, &type_header);
      }
      if ( (type_header.kind_qualifiers & 0xFu) >= 9
        && ((type_header.kind_qualifiers & 0xFu) <= 0xA || (type_header.kind_qualifiers & 0xF) == 0xC) )
      {
        descriptor = ccm_function_descriptor(&type_header);
        if ( old_descriptor == descriptor )
          set_derivation_at(&type_header, 0, 0, new_descriptor);
      }
    }
    result = (int *)*symbol;
  }
  return result;
}
