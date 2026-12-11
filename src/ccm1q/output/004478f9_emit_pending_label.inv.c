/* Inverse of emit_pending_label (004478f9), from its code: a label (nonzero) other than the
   current one: the section 0 (a line only when it changes) and its line (put_stmt_label_line
   for a statement label, else put_internal_label_line); the value the label, else the
   current one.  So a text gives: none (1) the value the current one, the label 0 or it;
   a line (2) the label and its kind (*statement), the current one any other than it. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_emit_pending_label(const char *text, int section_before, int value, int *statement)
{
  static char line[512];
  const char *at = text, *end;
  unsigned int number;
  int section;
  if ( !text[0] )
    return 1;
  if ( section_before != 0 )
  {
    if ( !(end = strchr(text, '\n')) || end - text + 1 >= (int)sizeof(line) )
      return 0;
    memcpy(line, text, (unsigned int)(end - text + 1)), line[end - text + 1] = 0;
    if ( inv_select_section(line, section_before, &section) || section )
      return 0;
    at = end + 1;
  }
  if ( inv_put_stmt_label_line(at, &number) >= 0 && (int)number == value )
    return *statement = 1, 2;
  if ( inv_put_internal_label_line(at, &number) >= 0 && (int)number == value )
    return *statement = 0, 2;
  return 0;
}
