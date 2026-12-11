/* Inverse of emit_aligned_label (00454e71), from its code: select_section of the section, a
   new internal id (ccm_new_internal_name_id) put as a label ("_" and its gensym digits),
   for an alignment other than 1 "\tALIGN\t" and its digit ("012345678"[alignment]), a
   newline, the stream checked (check_output_stream: C runtime), then
   new_valued_label_symbol(id, 8) with its flags +8 or 8.  So the text gives the section
   (its line, or the one before kept), the id (*id; the counter before by
   inv_ccm_new_internal_name_id) and the alignment (1 without the directive, else the
   digit's index 0..8; past the string the table's bytes: not read); the symbol its id and
   class 8 (no name), its flags 8.  1, or 0 when they are not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *align_directive_aligned __asm__("PTR_s_ALIGN_004ae7ac");
extern int internal_label_counter_aligned __asm__("DAT_004b70b0");

int inv_emit_aligned_label(const char *text, int section_before, unsigned int *symbol, int *section, unsigned int *id, int *alignment, int *counter_before)
{
  static char line[512], digits[16];
  const char *at = text, *end;
  unsigned int number, n, align = (unsigned int)strlen(align_directive_aligned);
  int got_value, got_class, named, ok, counter_after;
  InvInternalSymbol created;
  *section = section_before;
  if ( text[0] != '_' )
  {
    if ( !(end = strchr(text, '\n')) || end - text + 1 >= (int)sizeof(line) )
      return 0;
    memcpy(line, text, (unsigned int)(end - text + 1)), line[end - text + 1] = 0;
    if ( inv_select_section(line, section_before, section) )
      return 0;
    at = end + 1;
  }
  if ( at[0] != '_' || (n = (unsigned int)strspn(at + 1, "01234567")) == 0 || n >= sizeof(digits) )
    return 0;
  memcpy(digits, at + 1, n), digits[n] = 0;
  if ( inv_gensym(digits, &number) < 0 )
    return 0;
  *id = number, at += 1 + n;
  if ( !strncmp(at, align_directive_aligned, align) && at[align] >= '0' && at[align] <= '8' && at[align] != '1' )
    *alignment = at[align] - '0', at += align + 1;
  else
    *alignment = 1;
  if ( strcmp(at, "\n") || inv_ccm_new_internal_name_id((int)number, counter_before, &counter_after) < 0 || counter_after != internal_label_counter_aligned )
    return 0;
  if ( symbol[2] != 8 )
    return 0;
  symbol[2] = 0, ok = inv_new_valued_label_symbol(symbol, &got_value, &got_class, &named, &created), symbol[2] = 8;   /* (the creation's flags for its check) */
  return ok && (unsigned int)got_value == number && got_class == 8 && !named;
}
