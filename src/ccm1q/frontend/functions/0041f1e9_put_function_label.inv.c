/* Inverse of put_function_label (0041f1e9), from its code: the label line (put_label_line:
   '_', the name, a newline) and with the flag the text s_.STK_+2_004a448c after it.  So
   the text printed gives the name (put_label_line's inverse on the text up to its first
   newline) and the flag (the rest that text, or nothing): inv_put_function_label, the
   flag (0 or 1) or -1 when the text is not of the call. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char stk_text_function_label[] __asm__("s_.STK_+2_004a448c");
int inv_put_function_label(const char *text, char *name)
{
  static char line[2048];
  const char *end = strchr(text, '\n');
  unsigned int n;
  if ( !end || (n = (unsigned int)(end - text) + 1) >= sizeof(line) )
    return -1;
  memcpy(line, text, n), line[n] = 0;
  if ( inv_put_label_line(line, name) < 0 )
    return -1;
  if ( !text[n] )
    return 0;
  return strcmp(text + n, stk_text_function_label) ? -1 : 1;
}
