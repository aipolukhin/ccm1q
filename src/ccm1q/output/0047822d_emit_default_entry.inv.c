/* Inverse of emit_default_entry (0047822d), from its code: printed, tab, the directive, tab,
   "_", gensym of the number, "-_", the base and "\t; default" and a newline; the value the
   print's length.  So the text gives the directive (to the first tab), the label number
   (inv_gensym) and the base (to the tail) (inv_emit_default_entry: 1 with them, 0 when the
   text is not such a line). */
#include "ccm1q_raw.h"
#include "inverse.h"
/* the line's frame: tab, the directive to the next tab, "_", the label digits to "-_",
   the base to the tail given (searched from the end) */
static int frame(const char *text, const char *tail, InvSwitchEntry *entry)
{
  const char *tab, *dash, *end;
  size_t n;
  char digits[32];
  if ( strlen(text) < strlen(tail) || text[0] != '\t' || !(tab = strchr(text + 1, '\t')) || tab[1] != '_' || !(dash = strstr(tab + 2, "-_")) )
    return 0;
  for ( end = text + strlen(text) - strlen(tail); end > dash + 2 && strncmp(end, tail, strlen(tail)); --end )
    ;
  if ( end <= dash + 1 || strncmp(end, tail, strlen(tail)) || (n = (size_t)(tab - text - 1)) >= sizeof(entry->directive) || (size_t)(dash - tab - 2) >= sizeof(digits)
       || (size_t)(end - dash - 2) >= sizeof(entry->base) )
    return 0;
  memcpy(entry->directive, text + 1, n), entry->directive[n] = 0;
  memcpy(digits, tab + 2, (size_t)(dash - tab - 2)), digits[dash - tab - 2] = 0;
  memcpy(entry->base, dash + 2, (size_t)(end - dash - 2)), entry->base[end - dash - 2] = 0;
  entry->tail = end;
  return inv_gensym(digits, &entry->label) >= 0;
}
int inv_emit_default_entry(const char *text, InvSwitchEntry *entry)
{
  if ( !frame(text, "\t; default\n", entry) || strcmp(entry->tail, "\t; default\n") )
    return 0;
  entry->value = 0;
  return 1;
}
