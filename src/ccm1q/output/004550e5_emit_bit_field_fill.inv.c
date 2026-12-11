/* Inverse of emit_bit_field_fill (004550e5), from its code: 0 writes nothing; 1
   put_data_directive(1) and DAT_004a7bd4; another count put_data_directive(1), "[", the
   number, DAT_004a7bd8; the stream checked.  So a text gives the count: 0 for none, 1, or
   the number (its length), -1 for another text. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char single_fill_text[] __asm__("DAT_004a7bd4");
extern char count_fill_text[] __asm__("DAT_004a7bd8");

int inv_emit_bit_field_fill(const char *text, int *count)
{
  int size, n;
  unsigned int number;
  if ( !text[0] )
    return *count = 0, 0;
  if ( (n = inv_put_data_directive(text, &size)) <= 0 || size != 1 )
    return -1;
  if ( !strcmp(text + n, single_fill_text) )
    return *count = 1, (int)strlen(text);
  if ( text[n] != '[' )
    return -1;
  n += 1;
  {
    int m = inv_put_number(text + n, &number);
    if ( m < 0 || strcmp(text + n + m, count_fill_text) || (int)number == 0 || (int)number == 1 )
      return -1;
  }
  return *count = (int)number, (int)strlen(text);
}
