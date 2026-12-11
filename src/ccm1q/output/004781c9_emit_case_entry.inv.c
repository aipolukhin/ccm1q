/* Inverse of emit_case_entry (004781c9), from its code: printed, tab, the directive, tab,
   "_", gensym of the case record's +0x0c, "-_", the base, then a tab, "; case ", the value
   in decimal and "(0x" hex ")" and a newline; the value the last print's (1).  So the
   text gives the directive (to the first tab: a directive without tabs), the label number
   (inv_gensym), the base (to the last tail), and the value (the decimal and hex the same)
   (inv_emit_case_entry: 1 with them, 0 when the text is not such a line). */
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
int inv_emit_case_entry(const char *text, InvSwitchEntry *entry)
{
  unsigned long decimal, hex;
  char *after;
  if ( !frame(text, "\t; case ", entry) )
    return 0;
  decimal = strtoul(entry->tail + 8, &after, 10);
  if ( after == entry->tail + 8 || strncmp(after, "(0x", 3) )
    return 0;
  hex = strtoul(after + 3, &after, 16);
  if ( strcmp(after, ")\n") || decimal != hex )
    return 0;
  entry->value = (unsigned int)decimal;
  return 1;
}
