/* 00437ac0 clear_derivation_cache (READ: the 128 shared derivation tables DAT_004b7fc0 (00437ce9) forgotten) */
#include "ccm1q_raw.h"
extern void *derivation_cache __asm__("DAT_004b7fc0");
int clear_derivation_cache() __asm__("FUN_00437ac0");

int clear_derivation_cache()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 128; ++i )
  {
    result = i;
    *(&derivation_cache + i) = nullptr;
  }
  return result;
}
