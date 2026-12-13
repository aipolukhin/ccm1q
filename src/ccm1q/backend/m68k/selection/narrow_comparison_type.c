#include "compiler_abi.h"
extern short ccm_type_widths[];
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_variable_being_compared_to_ou[];
extern char str_signed[];
extern int __cdecl fits_signed(int, int);
extern char str_unsigned_6[];
extern int __cdecl fits_unsigned(int, int);
char __cdecl narrow_comparison_type(unsigned char *kind_byte, int constant, int constant_unsigned, char other_kind);

char __cdecl narrow_comparison_type(unsigned char *kind_byte, int constant, int constant_unsigned, char other_kind)
{
  char result_code;
  int other_width;
  int try_width;
  int too_large_signed;
  int too_large_unsigned;
  int own_width;
  int try_kind;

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
    report_format_0x12(str_variable_being_compared_to_ou, (int)str_unsigned_6);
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
