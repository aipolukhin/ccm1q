/* 0040470d weighted_cost (READ: scale pair x coefficient pair; opt_25 < 0: second*c2 + first*c1*opt_0c, 0: second only, > 0: first only) */
#include "ccm1q_raw.h"
extern char opt_25 __asm__("DAT_004be665");
extern __int16 opt_0c __asm__("DAT_004be64c");
int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");

int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients)
{
  int second; // [esp+Ch] [ebp-10h]
  int first; // [esp+10h] [ebp-Ch]
  int second_scale; // [esp+14h] [ebp-8h]
  int first_scale; // [esp+18h] [ebp-4h]

  if ( opt_25 >= 0 )
  {
    if ( opt_25 <= 0 )
    {
      if ( scales_or_null )
        second = scales_or_null->second;
      else
        second = 1;
      return second * coefficients->second;
    }
    else
    {
      if ( scales_or_null )
        first = scales_or_null->first;
      else
        first = 1;
      return first * coefficients->first;
    }
  }
  else
  {
    if ( scales_or_null )
      first_scale = scales_or_null->first;
    else
      first_scale = 1;
    if ( scales_or_null )
      second_scale = scales_or_null->second;
    else
      second_scale = 1;
    return second_scale * coefficients->second + first_scale * coefficients->first * (unsigned __int16)opt_0c;
  }
}
