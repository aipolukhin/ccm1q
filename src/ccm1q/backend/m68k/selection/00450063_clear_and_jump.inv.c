/* Inverse of clear_and_jump (00450063), from its code: reuse_entries_clear(0) then
   emit_jump_to_label.  So both inverses: the reuse lists (free-list prefixes) and the
   branch text (condition, label splits). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_clear_and_jump(const char *text, int section_before, int *condition, char *label, int *splits, int max, int *reuse_ways)
{
  *reuse_ways = inv_reuse_entries_clear(0);
  return inv_emit_jump_to_label(text, section_before, condition, label, splits, max);
}
