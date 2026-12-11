/* Inverse of set_asm_symbol_delimiters (00454a0d), from its code: by the text's length (strlen)
   0 the default "{}\" again; 1 its character both the open and the close delimiter; 2 the open
   and the close; 3 the open, the close and the escape character; then 1; longer 0 and nothing
   set.  So the value and the delimiters before and after give the texts: for 1 the default ""
   when the three are the default's, the one character when the open is the close and the
   escape kept, the two when the escape is kept, the three (inv_set_asm_symbol_delimiters: up to
   4, each exact); for 0 the delimiters as they were and any text longer than 3 (one family). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char default_asm_symbol_delimiters_sad[] __asm__("DAT_004a7b90");

static int put(InvAsmDelimiterText *out, int n, int max, int longer, const char *text)
{
  if ( n >= max )
    return n;
  out[n].longer = longer, strcpy(out[n].text, text);
  return n + 1;
}

int inv_set_asm_symbol_delimiters(int value, const InvAsmDelimiters *before, const InvAsmDelimiters *after, InvAsmDelimiterText *out, int max)
{
  char text[4];
  int n = 0;
  if ( !value )
    return before->open == after->open && before->close == after->close && before->escape == after->escape ? put(out, n, max, 1, "") : 0;
  if ( value != 1 || !after->open || !after->close )
    return 0;
  if ( after->open == default_asm_symbol_delimiters_sad[0] && after->close == default_asm_symbol_delimiters_sad[1]
       && after->escape == default_asm_symbol_delimiters_sad[2] )
    n = put(out, n, max, 0, "");
  if ( after->escape == before->escape )
  {
    if ( after->open == after->close )
      text[0] = after->open, text[1] = 0, n = put(out, n, max, 0, text);
    text[0] = after->open, text[1] = after->close, text[2] = 0, n = put(out, n, max, 0, text);
  }
  if ( after->escape )
    text[0] = after->open, text[1] = after->close, text[2] = after->escape, text[3] = 0, n = put(out, n, max, 0, text);
  return n;
}

int inv_set_asm_symbol_delimiters_holds(const InvAsmDelimiterText *family, const char *text)
{
  return family->longer ? strlen(text) > 3 : !strcmp(text, family->text);
}
