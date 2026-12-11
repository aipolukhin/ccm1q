/* Inverse of put_data_line (0041f1b0), from its code: put_data_directive of the size, the
   text, a newline.  So a line gives the size (inv_put_data_directive) and the text: 1, or 0
   for another line. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_data_line(const char *line, int *size, char *text, int max)
{
  int n = inv_put_data_directive(line, size), length;
  if ( n <= 0 )
    return 0;
  length = (int)strlen(line + n);
  if ( length < 1 || line[n + length - 1] != '\n' || length > max )
    return 0;
  memcpy(text, line + n, (unsigned int)(length - 1)), text[length - 1] = 0;
  return 1;
}
