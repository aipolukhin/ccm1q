/* Inverse of format_source_position (004927b0), from its code: diagnostic_location emptied,
   then "\"file\"" for a file, "(function)" for a function, "line %ld" for a line other than
   -1, " col %d" for a column other than -1 when show_column is set; the value the last
   sprintf's (the column's) or show_column.  So the text is read back by those pieces in
   order: a file and a function present or not (none), the line or -1, the column or -1
   (any without show_column); a quote or parenthesis inside a name makes several ways, the
   first that reads the whole text is kept (inv_format_source_position: 1 with the pieces,
   0 when the text is not such a one). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char diagnostic_location_format[] __asm__("DAT_004be8a0");
extern char show_column_format __asm__("DAT_004b58d8");

static int read_number(const char *text, const char *prefix, long *number)
{
  int n = (int)strlen(prefix), k;
  char *end;
  if ( strncmp(text, prefix, (unsigned int)n) )
    return -1;
  k = n + (text[n] == '-');
  if ( text[k] < '0' || text[k] > '9' || (text[k] == '0' && text[k + 1] >= '0' && text[k + 1] <= '9') )
    return -1;
  *number = strtol(text + n, &end, 10);
  return (int)(end - text);
}

/* the line and column pieces from here to the end */
static int read_tail(const char *text, InvSourcePosition *out)
{
  long number;
  int n;
  out->line = -1, out->column = -1;
  if ( (n = read_number(text, "line ", &number)) > 0 )
  {
    if ( number == -1 )
      return 0;
    out->line = number, text += n;
  }
  if ( show_column_format && (n = read_number(text, " col ", &number)) > 0 )
  {
    if ( number == -1 )
      return 0;
    out->column = (int)number, text += n;
  }
  return !*text;
}

static int read_function(const char *text, InvSourcePosition *out)
{
  const char *close;
  out->has_function = 0;
  if ( *text == '(' )
    for ( close = text + 1; (close = strchr(close, ')')); ++close )
    {
      out->has_function = 1, out->function = text + 1, out->function_length = (int)(close - text - 1);
      if ( read_tail(close + 1, out) )
        return 1;
    }
  out->has_function = 0;
  return read_tail(text, out);
}

int inv_format_source_position(const char *text, int value, InvSourcePosition *out)
{
  const char *close;
  memset(out, 0, sizeof(*out));
  if ( *text == '"' )
    for ( close = text + 1; (close = strchr(close, '"')); ++close )
    {
      out->has_file = 1, out->file = text + 1, out->file_length = (int)(close - text - 1);
      if ( read_function(close + 1, out) )
        goto read;
    }
  out->has_file = 0;
  if ( !read_function(text, out) )
    return 0;
read:
  if ( show_column_format && out->column != -1 )
  {
    char piece[24];
    return value == snprintf(piece, sizeof(piece), " col %d", out->column);
  }
  return value == show_column_format;
}
