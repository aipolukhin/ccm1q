/* Inverse of emit_label_symbol (00450253), from its code: reuse_entries_clear(0), the
   section 0 (select_section: a line only when it changes), put_internal_label_line of
   the number; class 8 gives 0, another class new_valued_label_symbol(number, class).  So
   the text gives the section before (its line or 0 kept) and the number (*label); the
   value: 0 for the class 8, else a symbol of that number (inv_new_valued_label_symbol: the
   class, *named) and a class other than 8; the reuse list empty, the free list's first k
   entries removed by it (inv_reuse_entries_clear(0): *max_removed).  1, or 0 when the
   text and state are not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int current_section_emit_label __asm__("DAT_004bd604");

int inv_emit_label_symbol(const char *text, int section_before, unsigned int *value, unsigned int *label, int *symbol_class, int *named, int *max_removed)
{
  static char line[512];
  const char *at = text, *end;
  int section, got_value;
  InvInternalSymbol created;
  if ( current_section_emit_label != 0 )
    return 0;
  if ( section_before != 0 )
  {
    if ( !(end = strchr(text, '\n')) || end - text + 1 >= (int)sizeof(line) )
      return 0;
    memcpy(line, text, (unsigned int)(end - text + 1)), line[end - text + 1] = 0;
    if ( inv_select_section(line, section_before, &section) || section != 0 )
      return 0;
    at = end + 1;
  }
  if ( inv_put_internal_label_line(at, label) < 0 )   /* (the whole rest: "_<octal>\n") */
    return 0;
  if ( (*max_removed = inv_reuse_entries_clear(0)) < 0 )
    return 0;
  if ( !value )
    return *symbol_class = 8, *named = 0, 1;
  if ( !inv_new_valued_label_symbol(value, &got_value, symbol_class, named, &created) || (unsigned int)got_value != *label )
    return 0;
  return 1;   /* (the class argument: as inv_new_valued_label_symbol gives it, but not 8) */
}
