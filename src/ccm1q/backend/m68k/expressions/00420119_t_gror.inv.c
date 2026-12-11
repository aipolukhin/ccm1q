/* Inverse of t_gror (00420119), from its code: the selector's width (backend_type_class,
   class_size_bytes) and register (register_names by its +0x1c); a count of 8 * width or more
   the internal error "t_gror - 1"; then one line per width: 1 "\tROR.B\t#n,R"; 2 "\tROR.W\t#n,R"
   for n <= 8, else "\tROL.W\t#(16 - n),R"; 4 "\tROR.L\t#n,R" for n <= 8, "\tROL.L\t#(32 - n),R"
   for n >= 24, else "\tSWAP\tR" and then "\tROR.L\t#(n - 16),R" above 16, "\tROL.L\t#(16 - n),R"
   below 16, nothing at 16; another width the internal error "t_gror - 2".  So the text gives
   the width, the register and the count back, one count per text (inv_t_gror: 1 and those, or
   0 not such a text). */
#include "ccm1q_raw.h"
#include "inverse.h"

/* "\tRO<d>.<s>\t#<n>,<register>\n" from text: its direction, size letter, number and register */
static int rotate_line(const char *text, char *direction, char *size, int *number, char *register_name, int register_size, const char **end)
{
  int used = 0;
  char tail;
  if ( sscanf(text, "\tRO%c.%c\t#%d,%31[^\n]%c%n", direction, size, number, register_name, &tail, &used) < 5 || tail != '\n' || !used )
    return 0;
  (void)register_size;
  *end = text + used;
  return (*direction == 'R' || *direction == 'L') && *number > 0;
}

int inv_t_gror(const char *text, InvRotate *out)
{
  char direction, size, second[32];
  int number, used = 0;
  const char *end;
  memset(out, 0, sizeof(*out));
  if ( !strncmp(text, "\tSWAP\t", 6) )
  {
    char tail;
    if ( sscanf(text, "\tSWAP\t%31[^\n]%c%n", out->register_name, &tail, &used) < 2 || tail != '\n' || !used )
      return 0;
    out->width = 4;
    if ( !text[used] )   /* (16: the swap alone) */
      return out->count = 16, 1;
    if ( !rotate_line(text + used, &direction, &size, &number, second, sizeof(second), &end) || size != 'L' || strcmp(second, out->register_name) || *end
         || number >= 8 )
      return 0;
    out->count = direction == 'R' ? 16 + number : 16 - number;
    return 1;
  }
  if ( !rotate_line(text, &direction, &size, &number, out->register_name, sizeof(out->register_name), &end) || *end )
    return 0;
  if ( size == 'B' )
    return direction == 'R' && number < 8 ? (out->width = 1, out->count = number, 1) : 0;
  if ( size == 'W' )
  {
    out->width = 2;
    if ( direction == 'R' )
      return number <= 8 ? (out->count = number, 1) : 0;
    return number < 8 ? (out->count = 16 - number, 1) : 0;
  }
  if ( size == 'L' )
  {
    out->width = 4;
    if ( direction == 'R' )
      return number <= 8 ? (out->count = number, 1) : 0;
    return number <= 8 ? (out->count = 32 - number, 1) : 0;
  }
  return 0;
}
