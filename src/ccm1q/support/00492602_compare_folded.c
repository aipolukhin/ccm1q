/* 00492602 compare_folded (READ: C runtime: a comparison of two strings folded by +32 (A-Z as a-z): the difference of the first folded characters that differ, 0 at the end of both (compare_folded_n bounded). Restored in Phase 3.) */
#include "ccm1q_raw.h"
int __cdecl compare_folded(_BYTE *left_text, char *right_text) __asm__("FUN_00492602");

int __cdecl compare_folded(_BYTE *left_text, char *right_text)
{
  int right_folded; // [esp+Ch] [ebp-Ch]
  int left_folded; // [esp+10h] [ebp-8h]

  while ( 1 )
  {
    left_folded = (char)*left_text > 90 || (char)*left_text < 65 ? (char)*left_text : (char)*left_text + 32;
    right_folded = *right_text > 90 || *right_text < 65 ? *right_text : *right_text + 32;
    if ( left_folded != right_folded || !*left_text )
      break;
    ++left_text;
    ++right_text;
  }
  return left_folded - right_folded;
}
