/* Inverse of rputs (0046f698), from its code: three passes over the text, then the
   section 0 (select_section: a line only when it changes) and the result written:
     1  forward: a quote at a line's start puts the pending text there (and empties it),
        another quote takes the text up to the next quote onto the pending text; a newline
        and the pending text end it;
     2  backward: a backquote after a newline puts the backward pending text there, another
        takes the text back to the previous backquote onto it (in order); the rest of it
        goes first;
     3  written: braces dropped; '^' skips to the next '^' outside braces (or an unmatched
        '}', or the end: the rest dropped); "$(" gives '{', "$)" gives '}', a byte 1 gives
        '`'; a newline after it all.
   So a text gives its body (after the section line, before the last newline): it holds no
   '^', quote, byte 1 or NUL, and ends with the first pass's newline and the pending text.
   Its texts are those that read to it through the passes — any braces and skipped
   comments, the moves — and inv_rputs gives the plain one: the body to its last newline
   escaped ('{' as "$(", '}' as "$)", '`' as byte 1, a '$' before '(' or ')' with "{}"
   after it), and the part after it as the pending text (one quote segment at the end;
   after a newline or at the start an empty insertion quote first).  The text's length, or
   -1 when none gives it. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int escape(const char *from, int length, char *to, int at, int max)
{
  int k;
  for ( k = 0; k < length; ++k )
  {
    char c = from[k];
    if ( at + 4 >= max )
      return -1;
    if ( c == '^' || c == '\'' || c == 1 || !c )
      return -1;
    if ( c == '{' )
      to[at++] = '$', to[at++] = '(';
    else if ( c == '}' )
      to[at++] = '$', to[at++] = ')';
    else if ( c == '`' )
      to[at++] = 1;
    else if ( c == '$' && k + 1 < length && (from[k + 1] == '(' || from[k + 1] == ')') )
      to[at++] = '$', to[at++] = '{', to[at++] = '}';
    else
      to[at++] = c;
  }
  return at;
}

int inv_rputs(const char *text, int section_before, char *input, int max, int *section)
{
  static char line[512];
  const char *body = text, *end, *last;
  int length, at;
  *section = section_before;
  if ( section_before != 0 )
  {
    if ( !(end = strchr(text, '\n')) || end - text + 1 >= (int)sizeof(line) )
      return -1;
    memcpy(line, text, (unsigned int)(end - text + 1)), line[end - text + 1] = 0;
    if ( inv_select_section(line, section_before, section) || *section != 0 )
      return -1;
    body = end + 1;
  }
  length = (int)strlen(body);
  if ( length < 2 || body[length - 1] != '\n' )
    return -1;
  --length;   /* (the newline written after it all) */
  for ( last = body + length - 1; last >= body && *last != '\n'; --last )
    ;
  if ( last < body )
    return -1;   /* (the first pass's newline) */
  if ( (at = escape(body, (int)(last - body), input, 0, max)) < 0 )
    return -1;
  if ( last + 1 < body + length )
  {
    /* the pending text: a quote segment at the end (an empty insertion first at a line's start) */
    if ( at + 3 >= max )
      return -1;
    if ( !at || input[at - 1] == '\n' )
      input[at++] = '\'';
    input[at++] = '\'';
    if ( (at = escape(last + 1, (int)(body + length - last - 1), input, at, max)) < 0 || at + 2 >= max )
      return -1;
    input[at++] = '\'';
  }
  input[at] = 0;
  return at;
}
