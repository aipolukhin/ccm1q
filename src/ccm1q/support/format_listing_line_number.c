#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char line_number_format[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char line_number_zero_text[];
unsigned short *__cdecl format_listing_line_number(unsigned short line_number, char *number_cache);

unsigned short *__cdecl format_listing_line_number(unsigned short line_number, char *number_cache)
{
  unsigned char *digit;

  if ( line_number )
  {
    if ( *(unsigned short *)number_cache != line_number )
    {
      if ( *(unsigned short *)number_cache + 1 == line_number )
      {
        digit = number_cache + 6;
        while ( (char)++*digit > 57 )
        {
          *digit-- = 48;
          if ( *digit == 32 )
            *digit = 48;
        }
      }
      else
      {
        lib_sprintf(number_cache + 2, line_number_format, line_number);
      }
    }
    *(unsigned short *)number_cache = line_number;
    return (unsigned short *)(number_cache + 2);
  }
  else
  {
    *(unsigned short *)number_cache = 0;
    lib_strcpy(number_cache + 2, line_number_zero_text);
    return (unsigned short *)(number_cache + 2);
  }
}
