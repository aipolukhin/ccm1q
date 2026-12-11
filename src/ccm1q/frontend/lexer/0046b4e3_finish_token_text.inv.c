/* Inverse of finish_token_text (0046b4e3), from its code: the token's (DAT_004bd134) code
   halfword set, the text at DAT_004bd12c ended; when the buffer held text (DAT_004bd240) a
   new cell of its length plus 7 (allocate_sized_block) linked after the last cell
   DAT_004bd138 (or as the token's +0x0c first), the last cell it, its +0 0, the buffer
   DAT_004bd144 copied after it (strcpy, the value the copy); else the value the text's
   end.  So with the flag and the last cell before: inv_finish_token_text_member, 1 when
   the state now and the value are the rule's, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *text_end_finish __asm__("DAT_004bd12c");
extern unsigned int *last_cell_finish __asm__("DAT_004bd138");
extern unsigned char *token_finish __asm__("DAT_004bd134");
extern char buffer_finish[252] __asm__("DAT_004bd144");
extern int held_finish __asm__("DAT_004bd240");
int inv_finish_token_text_member(short code, const char *value, const unsigned int *last_before)
{
  if ( *(const short *)token_finish != code || *text_end_finish )
    return 0;
  if ( !held_finish )
    return value == text_end_finish && last_cell_finish == last_before;
  if ( !last_cell_finish || last_cell_finish == last_before || last_cell_finish[0] )
    return 0;
  if ( last_before ? last_before[0] != (unsigned int)last_cell_finish : *(const unsigned int *)(token_finish + 12) != (unsigned int)last_cell_finish )
    return 0;
  return value == (const char *)(last_cell_finish + 1) && !strcmp(value, buffer_finish);
}
