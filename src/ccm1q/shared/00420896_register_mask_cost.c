/* 00420896 register_mask_cost (READ: 2 for the flag, 4 per data register bit (0..15), 12 per bit 16..23 of the mask) */
#include "ccm1q_raw.h"
int __cdecl register_mask_cost(int mask, int pair_flag) __asm__("FUN_00420896");

int __cdecl register_mask_cost(int mask, int pair_flag)
{
  int i; // [esp+Ch] [ebp-8h]
  int cost; // [esp+10h] [ebp-4h]

  if ( pair_flag )
    cost = 2;
  else
    cost = 0;
  for ( i = 1; i != 0x10000; i *= 2 )
  {
    if ( (i & mask) != 0 )
      cost += 4;
  }
  while ( i != 0x1000000 )
  {
    if ( (i & mask) != 0 )
      cost += 12;
    i *= 2;
  }
  return cost;
}
