/* 00487ead narrow_comparison_type (READ: construct_86_91: the comparison type narrowed to the narrowest kind from the other operand's up that holds the constant; "variable being compared to out of range" warnings) */
#include "ccm1q_raw.h"
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_variable_being_compared_to_ou[] __asm__("s_%s_variable_being_compared_to_ou_004b4ae0");
extern char str_signed[] __asm__("s_signed_004b4c0c");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern char str_unsigned_004b4c14[] __asm__("s_unsigned_004b4c14");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
char __cdecl narrow_comparison_type(_BYTE *kind_byte, int constant, int constant_unsigned, char other_kind) __asm__("FUN_00487ead");

char __cdecl narrow_comparison_type(_BYTE *kind_byte, int constant, int constant_unsigned, char other_kind)
{
  char result_code; // al
  int other_width; // [esp+Ch] [ebp-1Ch]
  int try_width; // [esp+10h] [ebp-18h]
  int too_large_signed; // [esp+14h] [ebp-14h]
  int too_large_unsigned; // [esp+18h] [ebp-10h]
  int own_width; // [esp+1Ch] [ebp-Ch]
  int try_kind; // [esp+24h] [ebp-4h]

  own_width = ccm_type_widths[*kind_byte & 0xF];
  too_large_unsigned = 0;
  too_large_signed = 0;
  if ( constant < 0 )
  {
    if ( constant_unsigned )
      too_large_unsigned = 1;
    else
      too_large_signed = 1;
  }
  other_width = ccm_type_widths[other_kind & 0xF];
  if ( (other_kind & 0x20) == 0 && (too_large_signed || !fits_signed(constant, 8 * other_width)) )
    report_format_0x12(str_variable_being_compared_to_ou, (int)str_signed);
  if ( (other_kind & 0x20) != 0 && (too_large_unsigned || !fits_unsigned(constant, 8 * other_width)) )
    report_format_0x12(str_variable_being_compared_to_ou, (int)str_unsigned_004b4c14);
  result_code = other_kind & 0xF;
  try_kind = other_kind & 0xF;
  while ( try_kind )
  {
    try_width = ccm_type_widths[try_kind];
    result_code = own_width;
    if ( try_width >= own_width )
      break;
    if ( !too_large_signed )
    {
      result_code = fits_signed(constant, 8 * try_width);
      if ( result_code )
      {
        if ( (other_kind & 0x20) == 0 || (result_code = other_width, try_width > other_width) )
        {
          *kind_byte = try_kind;
          result_code = try_kind;
          return result_code;
        }
      }
    }
    if ( !too_large_unsigned )
    {
      result_code = fits_unsigned(constant, 8 * try_width);
      if ( result_code )
      {
        if ( (other_kind & 0x20) != 0 )
        {
          *kind_byte = try_kind | 0x20;
          result_code = try_kind | 0x20;
          return result_code;
        }
      }
    }
    if ( try_kind == 2 )
    {
      try_kind = 3;
    }
    else if ( try_kind == 3 )
    {
      try_kind = 4;
    }
    else
    {
      try_kind = 0;
    }
  }
  return result_code;
}
