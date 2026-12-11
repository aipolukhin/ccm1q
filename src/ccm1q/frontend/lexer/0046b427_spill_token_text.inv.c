/* Inverse of spill_token_text (0046b427), from its code: the text at DAT_004bd12c ended;
   when the buffer held text (DAT_004bd240) a new 256-byte cell (allocate_sized_block)
   linked after the last cell DAT_004bd138 (or as the token's DAT_004bd134 +0x0c first),
   the last cell it, its +0 0, the buffer DAT_004bd144 copied after it (strcpy); then the
   flag 1, the buffer's first byte the character, DAT_004bd12c the buffer plus one,
   DAT_004bd130 249, the value the character.  The buffer's first byte before is in the
   copy (only that byte is overwritten).  So with the flag and the last cell before:
   inv_spill_token_text_member, 1 when the state now is the rule's (the cell's text the
   buffer from its second byte on), 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *text_end_spill __asm__("DAT_004bd12c");
extern unsigned int *last_cell_spill __asm__("DAT_004bd138");
extern unsigned char *token_spill __asm__("DAT_004bd134");
extern char buffer_spill[252] __asm__("DAT_004bd144");
extern int held_spill __asm__("DAT_004bd240");
extern int room_spill __asm__("DAT_004bd130");
int inv_spill_token_text_member(char c, char value, int held_before, const unsigned int *last_before)
{
  if ( value != c || held_spill != 1 || buffer_spill[0] != c || text_end_spill != buffer_spill + 1 || room_spill != 249 )
    return 0;
  if ( !held_before )
    return last_cell_spill == last_before;
  if ( !last_cell_spill || last_cell_spill == last_before || last_cell_spill[0] )
    return 0;
  if ( last_before ? last_before[0] != (unsigned int)last_cell_spill : *(const unsigned int *)(token_spill + 12) != (unsigned int)last_cell_spill )
    return 0;
  return !((const char *)(last_cell_spill + 1))[0] ? 0 : !strcmp((const char *)(last_cell_spill + 1) + 1, buffer_spill + 1);
}
