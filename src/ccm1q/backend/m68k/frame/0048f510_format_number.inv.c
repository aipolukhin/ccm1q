/* Inverse of format_number (0048f510), from its code: '-' and the magnitude when signed
   and negative; above 9 "0x" and hex_text, else hex_text's one digit.

   inv_format_number: the number of the text (the magnitude through inv_hex_text), the
   characters read, or -1 when the text is not format_number's spelling. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_format_number(const char *text, int *value)
{
  int i = text[0] == '-', n;
  unsigned int magnitude;
  if ( text[i] == '0' && text[i + 1] == 'x' )
  {
    if ( (n = inv_hex_text(text + i + 2, &magnitude)) < 0 || magnitude <= 9 )
      return -1;             /* (0..9 are printed as one digit) */
    i += 2 + n;
  }
  else
  {
    if ( (n = inv_hex_text(text + i, &magnitude)) != 1 || magnitude > 9 )
      return -1;
    i += 1;
  }
  if ( text[0] == '-' && (magnitude == 0 || magnitude > 0x80000000u) )
    return -1;               /* (the negated number had its sign bit set) */
  *value = text[0] == '-' ? -(int)magnitude : (int)magnitude;
  return i;
}

int snprintf(char *out, unsigned int size, const char *format, ...);

/* a line fprintf printed with one number text for its "%s" (the format's own text around
   it as the C library prints it): the number, the characters read, or -1 */
int inv_format_number_printed(const char *text, const char *format, int *value)
{
  static char printed[256];
  const char *mark;
  int before, after, n;
  snprintf(printed, sizeof(printed), format, "\001");
  if ( !(mark = strchr(printed, 1)) )
    return -1;
  before = (int)(mark - printed), after = (int)strlen(mark + 1);
  if ( strncmp(text, printed, before) || (n = inv_format_number(text + before, value)) < 0 || strncmp(text + before + n, mark + 1, after) )
    return -1;
  return before + n + after;
}

/* a line fprintf printed with no argument ("%%": '%'): the characters read, or -1 */
int inv_format_number_printed_text(const char *text, const char *format)
{
  static char printed[256];
  int n = snprintf(printed, sizeof(printed), format);
  return n >= 0 && !strncmp(text, printed, n) ? n : -1;
}
