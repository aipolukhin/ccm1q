/* Inverse of format_listing_line_number (00492900), from its code: the cache is a word (the
   number) and 5 characters with a 0 after them; 0 makes the text "    0"; the cached number again
   leaves the text; the next number increments the text in place (a '9' carries to '0' and a
   space before it becomes '0', then goes up); any other is printed "%5u"; the word is the number
   and the value the text (number_cache + 2).  The cache is written by this function alone,
   starting from 0 (open_listing_output), so its text is always "%5u" of its word, and each of
   the three paths keeps that: the number is the word after the call (inv_format_listing_line_number;
   the cache before is not recovered: every one gives the same cache after) and a call is the cache's (inv_format_listing_line_number_holds: 1 when the word is the number,
   the text its "%5u" and the value the text, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_format_listing_line_number(const char *number_cache)
{
  return *(const unsigned short *)number_cache;
}
int inv_format_listing_line_number_holds(unsigned int line_number, const char *number_cache, const void *value)
{
  char text[8];
  snprintf(text, sizeof text, "%5u", line_number & 0xFFFF);
  return value == number_cache + 2 && inv_format_listing_line_number(number_cache) == (int)(line_number & 0xFFFF)
         && !strcmp(number_cache + 2, text);
}
