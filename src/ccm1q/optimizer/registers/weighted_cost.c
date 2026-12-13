#include "compiler_abi.h"
#include "options_file.h"
int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);

int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients)
{
  int second;
  int first;
  int second_scale;
  int first_scale;

  if ( compiler_options.code_size_preference >= 0 )
  {
    if ( compiler_options.code_size_preference <= 0 )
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
    return second_scale * coefficients->second + first_scale * coefficients->first * (unsigned short)compiler_options.primary_cost_scale;
  }
}
