/* Inverse of emit_data_word (00449bc0), from its code: select_section of the section,
   put_data_directive of the size, the number (a byte's or a halfword's low bits for sizes
   1 and 2), a newline.  So a text gives the section (its line, or the one before kept),
   the size (inv_put_data_directive: 1, 2, 4) and the number: the value any with those low
   bits for sizes 1 and 2 (*care).  1, or 0 for another text. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_emit_data_word(const char *text, int section_before, int *section, int *size, unsigned int *number, unsigned int *care)
{
  static char line[512];
  const char *at = text, *end;
  int n;
  *section = section_before;
  if ( inv_put_data_directive(text, size) <= 0 )
  {
    if ( !(end = strchr(text, '\n')) || end - text + 1 >= (int)sizeof(line) )
      return 0;
    memcpy(line, text, (unsigned int)(end - text + 1)), line[end - text + 1] = 0;
    if ( inv_select_section(line, section_before, section) )
      return 0;
    at = end + 1;
  }
  if ( (n = inv_put_data_directive(at, size)) <= 0 )
    return 0;
  at += n;
  if ( (n = inv_put_number(at, number)) < 0 || strcmp(at + n, "\n") )
    return 0;
  *care = *size == 1 ? 0xff : *size == 2 ? 0xffff : 0xffffffffu;
  return (*number & ~*care) == 0;
}
