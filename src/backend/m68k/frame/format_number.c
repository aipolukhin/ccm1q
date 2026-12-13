#include "compiler_abi.h"
extern char *__cdecl hex_text(unsigned int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
char *__cdecl format_number(char *number_at, unsigned int number, int is_signed);

char *__cdecl format_number(char *number_at, unsigned int number, int is_signed)
{
  char *digits;

  if ( is_signed && (number & 0x80000000) != 0 )
  {
    *number_at++ = 45;
    number = -number;
  }
  if ( number > 9 )
  {
    *number_at = 48;
    number_at[1] = 120;
    number_at += 2;
  }
  digits = hex_text(number);
  return lib_strcpy(number_at, digits);
}
