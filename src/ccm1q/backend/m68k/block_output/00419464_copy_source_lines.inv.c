/* Inverse of copy_source_lines (00419464), from its code: with a source stream
   (DAT_004a3a4c) and an output, characters read until the line counter (DAT_004a3a48)
   reaches the wanted line, carriage returns dropped, each output line begun with ';', a
   newline counting a line; an end (EOF or 26) sets the counter -1 (a newline after an
   unfinished line).  So a written text gives the lines copied (its newlines): the counter
   before is the counter after less them (an end: -1 after, before any), the wanted line
   the counter after (none copied: any up to it).  1, or 0 for another text. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int source_line_counter_copy __asm__("DAT_004a3a48");

int inv_copy_source_lines(const char *text, int *counter_before, int *wanted_low, int *wanted_high)
{
  int lines = 0, at_start = 1;
  const char *at;
  for ( at = text; *at; ++at )
  {
    if ( at_start && *at != ';' )
      return 0;
    if ( at_start )
      at_start = 0;
    else if ( *at == '\n' )
      ++lines, at_start = 1;
    else if ( *at == '\r' )
      return 0;
  }
  if ( source_line_counter_copy == -1 )
    return *counter_before = -2, *wanted_low = (int)0x80000000, *wanted_high = 0x7fffffff, 1;   /* (an end: before any) */
  *counter_before = source_line_counter_copy - lines;
  if ( lines )
    *wanted_low = *wanted_high = source_line_counter_copy;
  else
    *wanted_low = (int)0x80000000, *wanted_high = source_line_counter_copy;
  return 1;
}
