/* Inverse of format_register_list (0041f4a9), from its code: the names (register_names,
   PTR_DAT_004abf78) of the mask's registers from first_register to last_register, in
   order, joined by '/'; true for more than one.

   inv_format_register_list: the registers of a list (ascending, each name the table's,
   strncmp; a name ends at '/', ',', a newline or the end), added to *mask, their number
   in *count; the characters read, or -1 when the text is not such a list. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *register_names[] __asm__("PTR_DAT_004abf78");
unsigned int strcspn(const char *s, const char *reject);

int inv_format_register_list(const char *text, int first, int last, int *mask, int *count)
{
  int i = 0, previous = first - 1, r;
  *count = 0;
  for ( ;; )
  {
    int length = (int)strcspn(text + i, "/,\n");
    for ( r = previous + 1; r <= last; ++r )
      if ( (int)strlen(register_names[r]) == length && !strncmp(text + i, register_names[r], length) )
        break;
    if ( r > last || !length )
      return -1;             /* not a name of the range, or not ascending */
    *mask |= 1 << r;
    ++*count;
    previous = r, i += length;
    if ( text[i] != '/' )
      return i;
    ++i;
  }
}
