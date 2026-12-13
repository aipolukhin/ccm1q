#include "compiler_abi.h"
int __cdecl register_mask_cost(int mask, int pair_flag);

int __cdecl register_mask_cost(int mask, int pair_flag)
{
  int i;
  int cost;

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
