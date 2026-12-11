/* 0047d2e4 decay_parameter_type (READ: a symbol of class 104 (+0x14) with flag 2 (+0x0b): its type (+0x18) made the pointer to it (make_pointer_type)) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
int __cdecl decay_parameter_type(int symbol) __asm__("FUN_0047d2e4");

int __cdecl decay_parameter_type(int symbol)
{
  int result; // eax
  SdsTypeHeaderCandidate source; // [esp+Ch] [ebp-14h] BYREF
  SdsTypeHeaderCandidate destination; // [esp+14h] [ebp-Ch] BYREF
  int symbol_bytes; // [esp+1Ch] [ebp-4h]

  symbol_bytes = symbol;
  result = *(char *)(symbol + 20);
  if ( result == 104 )
  {
    result = symbol_bytes;
    if ( (*(_BYTE *)(symbol_bytes + 11) & 2) != 0 )
    {
      copy_words8(&source, (_DWORD *)(symbol_bytes + 24));
      make_pointer_type(&source, &destination);
      return copy_words8((_DWORD *)(symbol + 24), &destination);
    }
  }
  return result;
}
