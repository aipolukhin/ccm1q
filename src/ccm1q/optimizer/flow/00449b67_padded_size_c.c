/* 00449b67 padded_size_c (READ: (n (opt_71 or 15 + 100) / 100 + 39) & ~31) */
#include "ccm1q_raw.h"
extern signed __int8 opt_71 __asm__("DAT_004be6b1");
unsigned int __cdecl padded_size_c(unsigned int logical_count) __asm__("FUN_00449b67");

unsigned int __cdecl padded_size_c(unsigned int logical_count)
{
  int padding_percent; // [esp+Ch] [ebp-4h]

  if ( opt_71 )
    padding_percent = opt_71;
  else
    padding_percent = 15;
  return (logical_count * (padding_percent + 100) / 0x64 + 39) & 0xFFFFFFE0;
}
