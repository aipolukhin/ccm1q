/* 00492fd0 convert_decimal_double (READ: a decimal floating text converted to a target double (the end, the status)) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl zero_double_words(_DWORD *a1) __asm__("FUN_0048f936");
extern int __cdecl scale_by_power_of_ten(int, int, int) __asm__("FUN_00493598");
extern int __cdecl ccm_multiply_fp(int a1, int a2, int a3) __asm__("FUN_0048fdef");
extern _UNKNOWN double_ten __asm__("DAT_004a0198");
extern int __cdecl ccm_add_fp(_DWORD *a1, _DWORD *a2, _DWORD *a3) __asm__("FUN_0048f97a");
extern unsigned char ccm1q_anchor_0049ffc8 __asm__("s_bad_options_file_004a0000");
#define digit_doubles_by_character (* ((int (*)[14]) ((unsigned int)(void *)&ccm1q_anchor_0049ffc8 + (unsigned int)(-56))))
extern unsigned int __cdecl negate_fp(unsigned int *a1, _DWORD *a2) __asm__("FUN_0048f954");
extern BOOL __cdecl nonzero(_DWORD *a1) __asm__("FUN_0048f850");
int __cdecl convert_decimal_double(unsigned int *result_double, char **text_cursor, int characters_left) __asm__("FUN_00492fd0");

int __cdecl convert_decimal_double(unsigned int *result_double, char **text_cursor, int characters_left)
{
  int decimal_exponent; // [esp+Ch] [ebp-28h]
  int digits_exponent; // [esp+Ch] [ebp-28h]
  int pending_zeros; // [esp+10h] [ebp-24h]
  int negative_mantissa; // [esp+14h] [ebp-20h]
  int exponent_value; // [esp+18h] [ebp-1Ch]
  int total_exponent; // [esp+18h] [ebp-1Ch]
  char underflowed; // [esp+1Ch] [ebp-18h]
  char overflowed; // [esp+20h] [ebp-14h]
  int significant_digits; // [esp+24h] [ebp-10h]
  int negative_exponent; // [esp+28h] [ebp-Ch]
  int divide_by_power; // [esp+28h] [ebp-Ch]
  char has_digits; // [esp+2Ch] [ebp-8h]
  char *scan; // [esp+30h] [ebp-4h]

  significant_digits = 0;
  has_digits = 0;
  pending_zeros = 0;
  scan = *text_cursor;
  negative_mantissa = 0;
  negative_exponent = 0;
  exponent_value = 0;
  decimal_exponent = 0;
  overflowed = 0;
  underflowed = 0;
  zero_double_words(result_double);
  if ( characters_left && (*scan == 43 || *scan == 45) )
  {
    if ( *scan == 45 )
      negative_mantissa = 1;
    if ( characters_left > 0 )
      --characters_left;
    ++scan;
  }
  while ( characters_left && *scan >= 48 && *scan <= 57 )
  {
    has_digits = 1;
    if ( significant_digits || *scan != 48 )
      ++significant_digits;
    if ( significant_digits <= 17 )
    {
      if ( *scan == 48 )
      {
        if ( significant_digits )
          ++pending_zeros;
      }
      else
      {
        if ( pending_zeros )
        {
          if ( !scale_by_power_of_ten((int)result_double, pending_zeros, 0) )
            overflowed = 1;
          pending_zeros = 0;
        }
        ccm_multiply_fp((int)result_double, (int)result_double, (int)&double_ten);
        ccm_add_fp(result_double, result_double, &digit_doubles_by_character[2 * *scan]);
      }
    }
    else if ( decimal_exponent >= 32750 )
    {
      overflowed = 1;
    }
    else
    {
      ++decimal_exponent;
    }
    if ( characters_left > 0 )
      --characters_left;
    ++scan;
  }
  if ( pending_zeros )
  {
    if ( !scale_by_power_of_ten((int)result_double, pending_zeros, 0) )
      overflowed = 1;
    pending_zeros = 0;
  }
  if ( characters_left && *scan == 46 )
  {
    if ( characters_left > 0 )
      --characters_left;
    ++scan;
    while ( characters_left && *scan >= 48 && *scan <= 57 )
    {
      has_digits = 1;
      if ( significant_digits || *scan != 48 )
        ++significant_digits;
      if ( significant_digits <= 17 )
      {
        if ( decimal_exponent <= -32750 )
          underflowed = 1;
        else
          --decimal_exponent;
        if ( significant_digits )
        {
          if ( *scan == 48 )
          {
            ++pending_zeros;
          }
          else
          {
            if ( pending_zeros )
            {
              if ( !scale_by_power_of_ten((int)result_double, pending_zeros, 0) )
                overflowed = 1;
              pending_zeros = 0;
            }
            ccm_multiply_fp((int)result_double, (int)result_double, (int)&double_ten);
            ccm_add_fp(result_double, result_double, &digit_doubles_by_character[2 * *scan]);
          }
        }
      }
      else
      {
        --significant_digits;
      }
      if ( characters_left > 0 )
        --characters_left;
      ++scan;
    }
  }
  digits_exponent = pending_zeros + decimal_exponent;
  if ( !has_digits )
    return 0;
  if ( negative_mantissa )
    negate_fp(result_double, result_double);
  if ( characters_left && (*scan == 101 || *scan == 69) )
  {
    if ( characters_left > 0 )
      --characters_left;
    ++scan;
    if ( characters_left && (*scan == 43 || *scan == 45) )
    {
      if ( *scan == 45 )
        negative_exponent = 1;
      if ( characters_left > 0 )
        --characters_left;
      ++scan;
    }
    if ( !characters_left || *scan < 48 || *scan > 57 )
    {
      zero_double_words(result_double);
      return 0;
    }
    while ( characters_left && *scan >= 48 && *scan <= 57 )
    {
      if ( exponent_value <= 3275 )
      {
        exponent_value = *scan - 48 + 10 * exponent_value;
      }
      else if ( negative_exponent )
      {
        underflowed = 1;
      }
      else
      {
        overflowed = 1;
      }
      if ( characters_left > 0 )
        --characters_left;
      ++scan;
    }
    if ( negative_exponent )
      exponent_value = -exponent_value;
  }
  if ( !significant_digits )
  {
    exponent_value = 0;
    digits_exponent = 0;
    overflowed = 0;
    underflowed = 0;
  }
  if ( exponent_value + digits_exponent <= 32750 )
  {
    if ( exponent_value + digits_exponent >= -32750 )
      total_exponent = digits_exponent + exponent_value;
    else
      total_exponent = -32750;
  }
  else
  {
    total_exponent = 32750;
  }
  divide_by_power = 0;
  if ( total_exponent < 0 )
  {
    divide_by_power = 1;
    total_exponent = -total_exponent;
  }
  if ( !scale_by_power_of_ten((int)result_double, total_exponent, divide_by_power) )
  {
    if ( divide_by_power )
      underflowed = 1;
    else
      overflowed = 1;
  }
  *text_cursor = scan;
  if ( overflowed )
  {
    if ( negative_mantissa )
      return -1;
    else
      return 1;
  }
  else
  {
    if ( underflowed )
      zero_double_words(result_double);
    if ( nonzero(result_double) || !significant_digits )
      return 0;
    else
      return 2;
  }
}
