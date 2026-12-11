/* Inverse of genasm_put_raw (0040632d), from its code: each character of the text written,
   with raw mode "!" before a line's first one; a newline ends the line (raw mode: then
   DAT_004a16ec, the "any written" flag *a2 0); *a2 1 per character, *a3 1 within a line.
   So a written text gives the source text: the characters without the "!" line starts and
   the terminators (raw mode), the line state before (*a3: a line already begun when the
   first "!" is missing).  The length of the text, -1 when not one written so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char raw_terminator_put[] __asm__("DAT_004a16ec");

int inv_genasm_put_raw(const char *written, int raw, char *text, int max, int *line_begun)
{
  unsigned int terminator = (unsigned int)strlen(raw_terminator_put);
  int n = 0, at_line_start = 1, first = 1;
  *line_begun = 0;
  while ( *written )
  {
    if ( raw && at_line_start )
    {
      if ( *written == '!' )
        ++written;
      else if ( first )
        *line_begun = 1;
      else
        return -1;
    }
    first = 0;
    if ( !*written || n >= max - 1 )
      return -1;
    text[n++] = *written, at_line_start = *written == '\n';
    ++written;
    if ( at_line_start && raw )
    {
      if ( strncmp(written, raw_terminator_put, terminator) )
        return -1;
      written += terminator;
    }
  }
  text[n] = 0;
  return n;
}
