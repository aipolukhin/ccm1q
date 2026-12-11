/* Inverse of emit_value_table_entry (004797a0), from its code: "\t<directive>\t0x<entry value in
   hex>" (format 004ae450), the comment "\t; case <case value>(0x<the same in hex>)" (004ae2e8)
   and the line end (004ae45c); the value the last print's (1).  So the text gives the directive
   (to the next tab), the entry value and the case value; printed back with the same formats it
   must be the text (inv_emit_value_table_entry: 1 with them, 0 when the text is not such a
   line). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char value_line_format_vt[] __asm__("s_%s_0x%lX_004ae450");
extern char case_comment_format_vt[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern char value_line_end_vt[] __asm__("DAT_004ae45c");
int inv_emit_value_table_entry(const char *text, InvValueEntry *entry)
{
  static char want[512];
  const char *tab;
  char *after;
  size_t n;
  int k;
  if ( text[0] != '\t' || !(tab = strchr(text + 1, '\t')) || !(n = (size_t)(tab - text - 1)) || n >= sizeof(entry->directive) || strncmp(tab, "\t0x", 3) )
    return 0;
  memcpy(entry->directive, text + 1, n), entry->directive[n] = 0;
  entry->entry_value = (unsigned int)strtoul(tab + 3, &after, 16);
  if ( strncmp(after, "\t; case ", 8) )
    return 0;
  entry->case_value = (unsigned int)strtoul(after + 8, &after, 10);
  k = snprintf(want, sizeof(want), value_line_format_vt, entry->directive, (unsigned long)entry->entry_value);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, case_comment_format_vt, (unsigned long)entry->case_value, (unsigned long)entry->case_value);
  snprintf(want + k, sizeof(want) - (unsigned int)k, "%s", value_line_end_vt);
  return !strcmp(want, text);
}

/* The generating direction (the decompiler, Phase 12 task 12): a value table's line as the code has it,
   "\t<directive>\t0x<value>" (format 004ae450; the comment the assembler drops), the directive of the entry width
   (t_gsdirect 0042068b: DC.B, DC.W, DC.L): 1 with the value, 0 else.  O(the line) */
int inv_emit_value_table_entry_generate(const char *line, int width, unsigned int *value)
{
  char directive[16];
  if ( sscanf(line, "\t%15[^\t]\t0x%x", directive, value) != 2 || strcmp(directive, width == 1 ? "DC.B" : width == 2 ? "DC.W" : "DC.L") )
    return 0;
  return 1;
}
