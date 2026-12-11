/* Inverse of end_drop_region (004666c1), from its code: the position of the stream, then
   ".+-" and a newline; drop_region_open cleared (its earlier value any).  So a text
   beginning with the marker line is one, its value the text's position: the characters
   read, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char end_drop_marker[4] __asm__("DAT_004ab8ec");

int inv_end_drop_region(const char *text)
{
  unsigned int n = strlen(end_drop_marker);
  return !strncmp(text, end_drop_marker, n) && text[n] == '\n' ? (int)n + 1 : -1;
}
