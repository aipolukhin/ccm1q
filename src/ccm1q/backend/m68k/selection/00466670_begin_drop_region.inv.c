/* Inverse of begin_drop_region (00466670), from its code: the position of the stream, then
   ".++" and a newline; drop_region_open set (its earlier value any).  So a text beginning
   with the marker line is one, its value the text's position: the characters read, or
   -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char begin_drop_marker[4] __asm__("DAT_004ab8e8");

int inv_begin_drop_region(const char *text)
{
  unsigned int n = strlen(begin_drop_marker);
  return !strncmp(text, begin_drop_marker, n) && text[n] == '\n' ? (int)n + 1 : -1;
}
