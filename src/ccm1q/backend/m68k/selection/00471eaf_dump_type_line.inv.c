/* Inverse of dump_type_line (00471eaf), from its code: to the stream ";   " (DAT_004ad1e4),
   the header's address (print_hex_word), then "  %-15s%*s%s%s" of: the line (the type
   class as hex_text_slot_a's "0x%02.2x"; with the word +8's bit 4 "(" the +0x2c word's
   text ")"; "c" for ccm_qualifier_test 0x40/1, "v" for 0x80/2), the indent + 1 wide " "
   (DAT_004ad208), and the name and "\n" — or "" and "" without one.  So the text gives the
   header's address and those pieces (the header's class, flag, word and qualifiers: their
   own inverses), whether a name was given, and the place the name starts: any from the
   first space the indent can give to the first character that is not one (a name may
   start with spaces), each with its indents (inv_dump_type_line_indents).  The class's
   digits end before a "c" when the class is read shorter (two ways at most).  The value
   (the second fprintf's count) is the text after the address.  Their number, 0 for
   another text. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char dump_type_prefix[] __asm__("DAT_004ad1e4");

/* the line from `at`: the class's digits `digits` long; its end, or 0 */
static const char *line_parse(const char *at, unsigned int digits, InvTypeLine *line)
{
  char text[16];
  unsigned int n;
  if ( digits < 2 || digits > 8 || (digits > 2 && at[2] == '0') )
    return 0;
  memcpy(text, at, digits + 2), text[digits + 2] = 0;
  if ( inv_hex_byte_text(text, &line->type_class) != (int)digits + 2 )
    return 0;
  at += digits + 2;
  line->flagged = 0, line->qualifier_40 = 0, line->qualifier_80 = 0;
  if ( *at == '(' )
  {
    int k = inv_hex_byte_text(at + 1, &line->slot_word);
    if ( k < 0 || at[1 + k] != ')' )
      return 0;
    line->flagged = 1, at += k + 2;
  }
  if ( *at == 'c' )
    line->qualifier_40 = 1, ++at;
  if ( *at == 'v' )
    line->qualifier_80 = 1, ++at;
  n = (unsigned int)strspn(at, " ");
  return n ? at : 0;
}

int inv_dump_type_line(const char *text, int value, InvTypeLine *lines)
{
  unsigned int prefix = (unsigned int)strlen(dump_type_prefix), digits, length;
  const char *at, *after, *end;
  int k, n = 0, count;
  if ( strncmp(text, dump_type_prefix, prefix) )
    return 0;
  at = text + prefix;
  if ( inv_print_hex_word(at, &lines[0].header) != 8 )
    return 0;
  at += 8;
  if ( value != (int)strlen(at) || strncmp(at, "  ", 2) )
    return 0;
  at += 2;
  if ( strncmp(at, "0x", 2) )
    return 0;
  digits = (unsigned int)strspn(at + 2, "0123456789abcdef");
  length = (unsigned int)strlen(text);
  for ( k = 0; k < 2; ++k )   /* (all the digits, or one less before a "c") */
  {
    InvTypeLine *line = &lines[n];
    unsigned int d = digits - (unsigned int)k, pad;
    if ( k && (!digits || at[2 + digits - 1] != 'c') )
      break;
    line->header = lines[0].header;
    if ( !(after = line_parse(at, d, line)) )
      continue;
    line->line_length = (int)(after - at), pad = line->line_length < 15 ? 15 - (unsigned int)line->line_length : 0;
    line->name_present = text[length - 1] == '\n';
    end = text + length - (line->name_present ? 1 : 0);
    count = (int)strspn(after, " ");
    if ( after + count > end )
      count = (int)(end - after);
    /* the indent's spaces: at least one after the padding; the name from there on */
    if ( (unsigned int)count < pad + 1 || (!line->name_present && after + count != end) )
      continue;
    line->name_low = (int)(after + pad + 1 - text), line->name_high = (int)(after + count - text), line->name_end = (int)(end - text);
    if ( !line->name_present )
      line->name_low = line->name_high;   /* (no name: the spaces all the indent's) */
    line->pad = (int)pad;
    ++n;
  }
  return n;
}

/* the indents giving m spaces of "%*s" with " ": m = max(1, |indent + 1|) */
int inv_dump_type_line_indents(int m, int *indents)
{
  if ( m < 1 )
    return 0;
  if ( m == 1 )
    return indents[0] = -2, indents[1] = -1, indents[2] = 0, 3;
  return indents[0] = m - 1, indents[1] = -m - 1, 2;
}
