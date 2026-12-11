/* Inverse of put_stk_directive (0041f785), from its code: the text "!\t.STK\t_999 =..."
   (str_stk_999) and DAT_004bd6b8 set.  So the text is that string (its length, or -1),
   the flag before any (1 after). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char stk_999_inverse[] __asm__("s_!_.STK__999_=_004a457c");
extern int stk_written_inverse __asm__("DAT_004bd6b8");

int inv_put_stk_directive(const char *text)
{
  unsigned int n = (unsigned int)strlen(stk_999_inverse);
  return !strncmp(text, stk_999_inverse, n) && stk_written_inverse == 1 ? (int)n : -1;
}
