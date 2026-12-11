/* Inverse of note_use_related_both (00462591), from its code: with an owner, its use on the current
   handle (DAT_004b8790: find_rewrite_use, made when missing) set as the expression's; for
   the mode 0 its phase word (+8) the expression, +0x21 and +0x23 one more, and the owner's related
   record index (related_record_index) added to the use's record chunks
   (add_related_index).  So the state after gives the use (the expression's +0x14) and
   inv_note_use_related_both_member reads a state before (the counters, the use's last index) against it:
   1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_handle_note_use_related_both __asm__("DAT_004b8790");

int inv_note_use_related_both_member(const unsigned char *use, const unsigned int *expression, const unsigned char *owner, int mode, const unsigned char *before)
{
  const unsigned int *chunk;
  if ( mode )
    return use[0x21] == before[0] && use[0x23] == before[1];
  if ( !(use[0x21] == (unsigned char)(before[0] + 1) && use[0x23] == (unsigned char)(before[1] + 1)) || *(const unsigned int *)(use + 8) != (unsigned int)expression )
    return 0;
  /* the index added (the owner's related record of the current handle): the last entry of
     the first chunk that had room (the ones before it full) */
  {
    const unsigned int *record;
    unsigned int index = 0xffffffffu;
    for ( record = *(const unsigned int *const *)(owner + 0x50); record; record = (const unsigned int *)record[0] )
      if ( record[3] == current_handle_note_use_related_both[3] && (const unsigned int *)record[4] == current_handle_note_use_related_both && !((const unsigned char *)record)[20] )
      {
        index = record[1];
        break;
      }
    for ( chunk = *(const unsigned int *const *)(use + 0x1c); chunk; chunk = (const unsigned int *)chunk[0] )
    {
      if ( (int)chunk[1] >= 1 && (int)chunk[1] <= 6 && chunk[2 + chunk[1] - 1] == index )
        return 1;
      if ( (int)chunk[1] < 6 )
        return 0;
    }
    return 0;
  }
}
