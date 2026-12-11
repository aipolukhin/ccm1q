/* Inverse of gen_tabentry (004796bb), from its code: the case pair at the index (counted
   through the case chunks; past them its message, ccm_template_error "gen_tabentry"), then
   "\t<directive>\t_<gensym of the pair's record +0x0c>-_<table name>" (format 004ae440), the
   comment "\t; case <the pair's value>(0x<the same in hex>)" (004ae2e8) and the line end
   (004ae44c); the value the last print's (1).  So the text gives the directive, the label
   number (inv_gensym of its digits), the table name and the case value; printed back with
   the same formats it must be the text (inv_gen_tabentry: 1 with them, 0 when the text is
   not such a line); the index is the position of the pair with that label and value in the
   case chunks (inv_gen_tabentry_index: the first such, -1 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char entry_line_format_te[] __asm__("s_%s__%s-_%s_004ae440");
extern char case_comment_format_te[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern char entry_line_end_te[] __asm__("DAT_004ae44c");
int inv_gen_tabentry(const char *text, InvSwitchEntry *entry)
{
  static char want[1024], digits[32];
  const char *tab, *dash, *comment;
  char *after;
  size_t n;
  int k;
  if ( text[0] != '\t' || !(tab = strchr(text + 1, '\t')) || tab[1] != '_' || !(dash = strstr(tab + 2, "-_")) || !(comment = strstr(dash, "\t; case ")) )
    return 0;
  if ( !(n = (size_t)(tab - text - 1)) || n >= sizeof(entry->directive) || (size_t)(dash - tab - 2) >= sizeof(digits) || (size_t)(comment - dash - 2) >= sizeof(entry->base) )
    return 0;
  memcpy(entry->directive, text + 1, n), entry->directive[n] = 0;
  memcpy(digits, tab + 2, (size_t)(dash - tab - 2)), digits[dash - tab - 2] = 0;
  memcpy(entry->base, dash + 2, (size_t)(comment - dash - 2)), entry->base[comment - dash - 2] = 0;
  entry->value = (unsigned int)strtoul(comment + 8, &after, 10);
  entry->tail = comment;
  k = snprintf(want, sizeof(want), entry_line_format_te, entry->directive, digits, entry->base);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, case_comment_format_te, (unsigned long)entry->value, (unsigned long)entry->value);
  snprintf(want + k, sizeof(want) - (unsigned int)k, "%s", entry_line_end_te);
  return !strcmp(want, text) && inv_gensym(digits, &entry->label) >= 0;
}
int inv_gen_tabentry_index(const void *case_table, const InvSwitchEntry *entry)
{
  const unsigned int *chunk;
  int index = 0;
  unsigned int k;
  for ( chunk = (const unsigned int *)((const unsigned int *)case_table)[11]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( k = 0; chunk[1] > k; ++k, ++index )
      if ( chunk[2 * k + 2] == entry->value && *(const unsigned int *)(chunk[2 * k + 3] + 12) == entry->label )
        return index;
  return -1;
}

/* The generating direction (the decompiler, Phase 12 task 12): an offset table's line as the code has it,
   "\t<directive>\t<label>-<table>" (format 004ae440; the case comment the assembler drops; the labels' spelling the
   input's): 1 with the case's label when the line is an entry of `table`, 0 else.  O(the line) */
int inv_gen_tabentry_generate(const char *line, const char *table, char *label)
{
  char directive[16], target[64], base[64];
  if ( sscanf(line, "\t%15[^\t]\t%63[^-\n]-%63[^\n\t ]", directive, target, base) != 3 || strncmp(directive, "DC.", 3) || strcmp(base, table) )
    return 0;
  snprintf(label, 64, "%s", target);
  return 1;
}
