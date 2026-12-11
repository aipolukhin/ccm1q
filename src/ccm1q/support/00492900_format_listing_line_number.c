/* 00492900 format_listing_line_number (READ: a listing line number as text in its cache (a word, the number, then 5 characters and a 0): 0 the text "    0"; the cached number again unchanged; the next one the text incremented in place (a carry turns '9' into '0' and a space before into '0', then up); any other "%5u"; the value the text. open_listing_output (0) and listing_note_label. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char line_number_format[] __asm__("DAT_004b5d78");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char line_number_zero_text[] __asm__("s_0_004b5d70");
unsigned __int16 *__cdecl format_listing_line_number(unsigned __int16 line_number, char *number_cache) __asm__("FUN_00492900");

unsigned __int16 *__cdecl format_listing_line_number(unsigned __int16 line_number, char *number_cache)
{
  _BYTE *digit; // [esp+Ch] [ebp-4h]

  if ( line_number )
  {
    if ( *(unsigned __int16 *)number_cache != line_number )
    {
      if ( *(unsigned __int16 *)number_cache + 1 == line_number )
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
    *(_WORD *)number_cache = line_number;
    return (unsigned __int16 *)(number_cache + 2);
  }
  else
  {
    *(_WORD *)number_cache = 0;
    lib_strcpy(number_cache + 2, line_number_zero_text);
    return (unsigned __int16 *)(number_cache + 2);
  }
}
