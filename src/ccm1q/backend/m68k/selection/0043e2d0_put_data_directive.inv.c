/* Inverse of put_data_directive (0043e2d0), from its switch: sizes 1, 2, 4 print their
   directive ("\tDB\t", "\tDW\t", "\tDL\t"), the other sizes nothing.  So a text that
   begins with a directive gives its size and the directive's length; 0 characters stand
   for the other sizes (*size 0: every size but 1, 2, 4). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *data_directives_inverse[3] __asm__("PTR_DAT_004ae7b4");   /* sizes 1, 2, 4 */

int inv_put_data_directive(const char *text, int *size)
{
  static const int sizes[3] = {1, 2, 4};
  int k;
  for ( k = 0; k < 3; ++k )
    if ( !strncmp(text, data_directives_inverse[k], strlen(data_directives_inverse[k])) )
      return *size = sizes[k], (int)strlen(data_directives_inverse[k]);
  *size = 0;
  return 0;
}
