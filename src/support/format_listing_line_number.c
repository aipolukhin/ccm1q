#include "listing_text.h"

int lib_sprintf(char *buffer, const char *format, ...);
char *lib_strcpy(char *destination, const char *source);
extern char line_number_format[];
extern char line_number_zero_text[];

const char *format_listing_line_number(unsigned short line_number, SdsListingLineCache *cache)
{
  if (!line_number) {
    lib_strcpy(cache->text, line_number_zero_text);
  } else if (cache->line_number != line_number) {
    if (cache->line_number + 1 == line_number) {
      char *digit = &cache->text[LISTING_LINE_DIGITS - 1];
      while (++*digit > '9') {
        *digit-- = '0';
        if (*digit == ' ')
          *digit = '0';
      }
    } else {
      lib_sprintf(cache->text, line_number_format, line_number);
    }
  }
  cache->line_number = line_number;
  return cache->text;
}
