/* Inverse of get_life_info (004528df), from its code: the out's +0x10 the list holder, +0x0c
   the position, +4 none; from the start (or the holder's first) cell: a position below the
   statement count (DAT_004bd648): the cells of kind 81 (+0x14) before the position (+0x2c)
   passed; one at the position: tag 0 (bit 28 of +4) the out's kind 2 and its +4 the cell,
   the value the cell; tag 1 or 2 kind 0, +4 the cell, +8 the owner's binding at the
   position (find_binding_at, the value); another tag the template error; none at it kind 1,
   the value the out.  A position not below: the last cell of the run of kind 81 (none
   after the start: the template error); kind 3 when it is at the last statement with flag
   4 (+0x0a), else 4, the value the out.  So the out now and the trace (find_binding_at or
   none) are a member when they are that rule's (inv_get_life_info_member: 1, or 0; -1 for
   the template errors and an empty start). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int statement_count_life __asm__("DAT_004bd648");
int inv_get_life_info_member(const unsigned int *out, const unsigned int *const *list, unsigned int position, const unsigned char *owner, const unsigned int *start,
                             const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *cell = start ? start : list[0], *last;
  if ( (const unsigned int *const *)out[4] != list || out[3] != position || !cell )
    return !cell ? -1 : 0;
  if ( position < statement_count_life )
  {
    unsigned int tag;
    for ( last = cell; cell; cell = (const unsigned int *)cell[0] )
    {
      last = cell;
      if ( ((const unsigned char *)cell)[20] != 81 || cell[11] >= position )
        break;
    }
    if ( ((const unsigned char *)last)[20] != 81 || last[11] != position )
      return !count && out[0] == 1 && !out[1] && value == out;
    tag = last[1] >> 28 & 7;
    if ( !tag )
      return !count && out[0] == 2 && (const unsigned int *)out[1] == cell && value == cell;
    if ( tag > 2 )
      return -1;
    return count == 1 && calls[0].kind == INV_DRIVER_FIND_BINDING && calls[0].a == (unsigned int)owner && calls[0].b == position && calls[0].c == 1
           && out[0] == 0 && (const unsigned int *)out[1] == cell && out[2] == calls[0].value && (unsigned int)value == calls[0].value;
  }
  for ( ;; )
  {
    const unsigned int *next = (const unsigned int *)cell[0];
    if ( !next || ((const unsigned char *)next)[20] != 81 )
    {
      if ( !next )
        return -1;
      break;
    }
    cell = next;
  }
  return !count && !out[1] && value == out && out[0] == (cell[11] == statement_count_life - 1 && (((const unsigned char *)cell)[10] & 4) ? 3u : 4u);
}
