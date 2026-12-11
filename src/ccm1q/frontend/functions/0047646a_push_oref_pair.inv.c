/* Inverse of push_oref_pair (0047646a), from its code: a new 8-byte cell
   (allocate_block8_58) with the word at +4 and the record's +0x1c list before at +0,
   pushed as the list's head, the value it.  So the list before is the cell's +0 and the
   word its +4 (inv_push_oref_pair: 1 with *head_before, 0 when the value is not the
   head now). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_push_oref_pair(const unsigned int *record, unsigned int word, const unsigned int *value, const unsigned int **head_before)
{
  if ( (const unsigned int *)record[7] != value || value[1] != word )
    return 0;
  *head_before = (const unsigned int *)value[0];
  return 1;
}
