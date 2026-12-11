/* Inverse of emit_jump_to_label (00450010), from its code: select_section(0) (the region
   line when the section was another), then emit_branch of the condition and the label
   gensym(number) with the suffix (strncat: its first 65 characters).  So the region line
   (inv_select_section) and the branch (inv_emit_branch) are read back, and the label
   splits after its octal digits: every split whose digits are a gensym name
   (inv_gensym) is one (the suffix any longer when 65 characters are left): their number,
   splits[k] the digits' length (-2: condition 12, nothing printed). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_emit_jump_to_label(const char *text, int section_before, int *condition, char *label, int *splits, int max)
{
  static char line[512], digits[64];
  const char *at = text, *end;
  int section, n = 0, k, length;
  unsigned int number;
  if ( (end = strchr(text, '\n')) && text[0] && strncmp(text, "\tB", 2) && strncmp(text, "\tFB", 3) )
  {
    length = (int)(end - text) + 1;
    if ( length >= (int)sizeof(line) )
      return -1;
    memcpy(line, text, (unsigned int)length), line[length] = 0;
    if ( inv_select_section(line, section_before, &section) || section != 0 )
      return -1;
    at = text + length;
  }
  else if ( section_before != 0 )
    return -1;
  if ( inv_emit_branch(at, condition, label) != (int)strlen(at) )
    return -1;
  if ( *condition == 12 )
    return *at ? -1 : -2;   /* (nothing printed: the number and suffix any) */
  for ( k = 1; label[k - 1] >= '0' && label[k - 1] <= '7' && k < (int)sizeof(digits) && n < max; ++k )
  {
    memcpy(digits, label, (unsigned int)k), digits[k] = 0;
    if ( inv_gensym(digits, &number) == 0 && strlen(label + k) <= 65 )
      splits[n++] = k;
  }
  return n;
}
