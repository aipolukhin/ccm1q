/* Inverse of zapreg (0046f319), from its code: the register's name is the part in braces
   when the text has a '{' (copy_register_name: at most 19 characters, "zapreg, zap, bad
   partition" without its '}'), else the text; "&X&" with a letter below register_count is
   that placeholder's register (A.. 0.., a.. 0..), else the register_names entry of that
   exact name; a register found has its mask invalidated (backend_invalidate_register_mask
   of register_masks[i]), none is "zapreg, bad zap:%s".  So the trace (the invalidation's
   record when found) and the text are a member when the text names that register, or none
   with no record (inv_zapreg_member: 1 with the register in *index (-1 none), 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const char *register_names_zapreg[] __asm__("PTR_DAT_004abf78");
extern unsigned char register_count_zapreg __asm__("DAT_004ac10c");
extern unsigned int register_masks_zapreg[24] __asm__("DAT_004bc490");
int inv_zapreg_member(const char *text, const InvDriverCall *calls, int count, int *index)
{
  char name[20];
  const char *open = strchr(text, '{'), *close, *s = text;
  int i, n, letter;
  *index = -1;
  if ( open )
  {
    if ( !(close = strchr(open + 1, '}')) || close - open - 1 + 1 > 20 )
      return -1;   /* (the fatal template errors) */
    strncpy(name, open + 1, (unsigned int)(close - open - 1)), name[close - open - 1] = 0, s = name;
  }
  n = (int)strlen(s);
  letter = s[1] < 'A' || s[1] >= 'Z' + 1 ? s[1] - 'a' : s[1] - 'A';
  if ( s[0] == '&' && register_count_zapreg > letter && s[2] == '&' )
    i = letter;
  else
    for ( i = 0; register_names_zapreg[i] && ((int)strlen(register_names_zapreg[i]) != n || strncmp(s, register_names_zapreg[i], (unsigned int)n)); ++i )
      ;
  if ( !register_names_zapreg[i] )
    return count == 0;
  *index = i;
  return count == 1 && calls[0].kind == INV_DRIVER_INVALIDATE_MASK && calls[0].a == register_masks_zapreg[i];
}
