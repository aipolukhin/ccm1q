/* Inverse of ccm_edit_displacement (0041ff4c), from its code: the displacement's text
   (format_number) goes into the fragment: at its start when the fragment begins with "(A"
   or a register placeholder "(&X&" (then without its '+'), else as "+text" after the
   fragment's first token (past the leading '(' ')' ','s, up to the next of them).  So the
   inserted text is taken back out: from the start when there the text is followed by "(A"
   or "(&X&", else as the end of the edited first token ("+text" there); the new length,
   or -1 when not one an edit leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *__cdecl format_number_text(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");   /* (the known text: the compiler's own spelling) */

extern char register_count_edit __asm__("DAT_004ac10c");

static int is_register_start(const char *f)
{
  int letter;
  if ( f[0] != '(' )
    return 0;
  if ( f[1] == 'A' )
    return 1;
  if ( f[1] != '&' )
    return 0;
  letter = f[2] < 'A' || f[2] >= '[' ? f[2] - 'a' : f[2] - 'A';
  return (unsigned char)register_count_edit > letter && f[3] == '&';
}

int inv_ccm_edit_displacement(int displacement, char *fragment, int length)
{
  char text[16];
  int n, at, token_end;
  format_number_text(text, (unsigned int)displacement, 0);
  n = (int)strlen(text);
  if ( length >= n && !strncmp(fragment, text, (unsigned int)n) && is_register_start(fragment + n) )
  {
    memmove(fragment, fragment + n, (unsigned int)(length - n + 1));
    return length - n;
  }
  for ( at = 0; at < length && (fragment[at] == '(' || fragment[at] == ')' || fragment[at] == ','); ++at )
    ;
  for ( token_end = at; token_end < length && fragment[token_end] != '(' && fragment[token_end] != ')' && fragment[token_end] != ','; ++token_end )
    ;
  if ( token_end - at < n + 1 || fragment[token_end - n - 1] != '+' || strncmp(fragment + token_end - n, text, (unsigned int)n) )
    return -1;
  memmove(fragment + token_end - n - 1, fragment + token_end, (unsigned int)(length - token_end + 1));
  return length - n - 1;
}
