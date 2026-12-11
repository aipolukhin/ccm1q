/* Inverse of emit_float_constant (00449c4e), from its code: select_section of the section,
   put_data_directive(4) (its directive text), for size 4 put_number of the narrowed float, for 8
   both words by put_number with a comma (high word first, or low first with DAT_004bdb03),
   then a newline (another size: no number).  So the text gives the section
   (inv_select_section's line), the words (inv_put_number) and the size (4, 8, or 0: any
   other); a float's doubles by inv_ccm_narrow_float_encoding. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char low_word_first_float __asm__("DAT_004bdb03");

int inv_emit_float_constant(const char *text, int section_before, int *section, int *size, unsigned int *words)
{
  static char line[512];
  const char *at = text, *end;
  int length, n, size_bytes;
  unsigned int a, b;
  *section = section_before;
  if ( inv_put_data_directive(text, &size_bytes) <= 0 && (end = strchr(text, '\n')) )   /* (else no section line: the section as it was) */
  {
    length = (int)(end - text) + 1;
    if ( length >= (int)sizeof(line) )
      return -1;
    memcpy(line, text, (unsigned int)length), line[length] = 0;
    if ( inv_select_section(line, section_before, section) )
      return -1;
    at = text + length;
  }
  if ( (n = inv_put_data_directive(at, &size_bytes)) <= 0 || size_bytes != 4 )
    return -1;
  at += n;
  if ( !strcmp(at, "\n") )
    return *size = 0, 1;
  if ( (n = inv_put_number(at, &a)) < 0 )
    return -1;
  at += n;
  if ( *at == '\n' && !at[1] )
    return *size = 4, words[0] = a, 1;
  if ( *at != ',' || (n = inv_put_number(at + 1, &b)) < 0 || strcmp(at + 1 + n, "\n") )
    return -1;
  *size = 8;
  if ( low_word_first_float )
    words[0] = b, words[1] = a;
  else
    words[0] = a, words[1] = b;
  return 1;
}
