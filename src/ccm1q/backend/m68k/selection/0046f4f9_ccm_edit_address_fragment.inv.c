/* Inverse of ccm_edit_address_fragment (0046f4f9), from its code: the template's text
   (count characters, "$m" replaced by format_number of stack_alignment) goes in after
   every '%' of the fragment (the scan going on past what it put in).  So that text is
   taken back out after each '%' (the same text built from the template); the new length,
   or -1 when a '%' is not followed by it. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *__cdecl format_number_text(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");   /* (the known text: the compiler's own spelling) */

extern int stack_alignment_edit __asm__("DAT_004bc810");

int inv_ccm_edit_address_fragment(const char *source, int count, char *fragment, int length)
{
  char text[160];
  int i, n = 0, at;
  if ( !count )
    return length;
  for ( i = 0; i < count; ++i )
    if ( source[i] == '$' && source[i + 1] == 'm' )
    {
      ++i;
      format_number_text(text + n, (unsigned int)stack_alignment_edit, 0);
      n += (int)strlen(text + n);
    }
    else
      text[n++] = source[i];
  for ( at = 0; at < length; ++at )
    if ( fragment[at] == '%' )
    {
      if ( length - at - 1 < n || memcmp(fragment + at + 1, text, (unsigned int)n) )
        return -1;
      memmove(fragment + at + 1, fragment + at + 1 + n, (unsigned int)(length - at - n));
      length -= n;
    }
  return length;
}
