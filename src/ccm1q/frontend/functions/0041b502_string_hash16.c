/* 0041b502 string_hash16 (READ: the string's byte sum (a signed byte) modulo 16) */
#include "ccm1q_raw.h"
int __cdecl string_hash16(_BYTE *text) __asm__("FUN_0041b502");

int __cdecl string_hash16(_BYTE *text)
{
  char byte_sum; // [esp+Ch] [ebp-4h]

  byte_sum = 0;
  while ( *text )
    byte_sum += *text++;
  return byte_sum & 0xF;
}
