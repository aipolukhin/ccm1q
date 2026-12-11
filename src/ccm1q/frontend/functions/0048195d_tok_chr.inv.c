/* Inverse of tok_chr (0048195d), from its code: characters decoded at the tokenizer's position
   (decode_string_char of DAT_004b9d54 and the end flag) until one is not the end or the end
   came by a quote (the byte before the position not 0); an end at a text's 0 moves to the
   next continuation cell (DAT_004b9d50, by +0: its text from +4; none: the template error);
   each decode with the overflow flag DAT_004be891 set sets *overflow; the value the last
   decode's.  So the cells before, *overflow before and the trace of the decode calls (each
   with its start, end flag and position after) are a member when the replay gives the
   calls, positions and cells, the flag and the value (inv_tok_chr_member: 1, or 0; -1 for
   the template error); each decode is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const char *position_tok_chr __asm__("DAT_004b9d54");
extern const unsigned int *cells_tok_chr __asm__("DAT_004b9d50");
int inv_tok_chr_member(const char *end_flag, const char *overflow, const unsigned int *cells_before, char overflow_before, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *cells = cells_before;
  unsigned int start = 0;
  int k, overflowed = 0;
  (void)end_flag;
  for ( k = 0; k < count; ++k )
  {
    const InvDriverCall *d = &calls[k];
    if ( d->kind != INV_DRIVER_DECODE_CHAR || d->a != (unsigned int)&position_tok_chr || (k && d->c != start) )
      return 0;
    overflowed |= d->out != 0;   /* (the overflow flag after the decode) */
    if ( !d->d || ((const char *)d->e)[-1] )
    {
      if ( k != count - 1 )
        return 0;
      return position_tok_chr == (const char *)d->e && cells_tok_chr == cells && (int)d->value == value && *overflow == (overflowed ? 1 : overflow_before);
    }
    if ( !cells )
      return -1;
    start = (unsigned int)(cells + 1), cells = (const unsigned int *)cells[0];
  }
  return 0;
}
