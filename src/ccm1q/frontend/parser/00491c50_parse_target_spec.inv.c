/* Inverse of parse_target_spec (00491c50), from its code: the text's parts (each up to its
   '/', all of it for a text beginning "m32r") each found in target_table (find_target_entry)
   within one family (+9), at most one a processor (+8 0), their magics (+4) or'ed; a
   processor found is trgt_init(the magic, its index), the value its; another way is the
   "unknown target" message (00495f10, a trap stub: -1).  So the trace (the finds at the
   parts' starts, trgt_init's record) gives the magic and the index (inv_parse_target_spec_member:
   1, or 0; -1 for the trap stub's case). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned char target_table_spec[] __asm__("PTR_s_68000_004ab950");
int inv_parse_target_spec_member(const char *text, int value, const InvDriverCall *calls, int count)
{
  const char *part = text;
  int m32r = (part[0] | 32) == 'm' && part[1] == '3' && part[2] == '2' && (part[3] | 32) == 'r', k = 0, processor = -1;
  unsigned int magic = 0, family = 0;
  while ( *part )
  {
    int entry;
    const unsigned char *e;
    if ( k >= count || calls[k].kind != INV_DRIVER_FIND_TARGET || calls[k].a != (unsigned int)part )
      return 0;
    entry = (int)calls[k++].value;
    if ( entry < 0 )
      return -1;
    e = target_table_spec + 12 * entry;
    if ( family && e[9] != family )
      return -1;
    family = e[9];
    if ( !e[8] )
    {
      if ( processor >= 0 )
        return -1;
      processor = entry;
    }
    magic |= *(const unsigned short *)(e + 4);
    while ( *part )   /* (past the part's '/') */
      if ( *part++ == '/' && !m32r )
        break;
  }
  if ( processor < 0 )
    return -1;
  return k == count - 1 && calls[k].kind == INV_DRIVER_TRGT_INIT && calls[k].a == (magic & 0xffff) && (int)calls[k].b == processor && value == (int)calls[k].value;
}
