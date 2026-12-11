/* Inverse of begin_char_constant (0041aaad), from its code: with a replayed token
   (replayed_token_list) the cursor at its text (+0x10 word) and no next cell, else at the
   scanned token's text (+0x10 bytes) and its first text cell (+0x0c word); a leading L
   skipped; the quote the character there, the cursor past it; the decoder state
   (string_char_state) 0.  So the cursor, the cell, the quote and the state before are lost
   (any): the state after holds when so (inv_begin_char_constant_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern const unsigned char *char_constant_cursor_begin __asm__("DAT_004b73cc");
extern unsigned int char_constant_next_cell_begin __asm__("DAT_004b73d4");
extern const unsigned int *replayed_token_list_begin __asm__("DAT_004b73dc");
extern const unsigned char *scanned_token_begin __asm__("DAT_004a2e1c");
extern unsigned char char_constant_quote_begin __asm__("DAT_004be892");
extern unsigned char string_char_state_begin __asm__("DAT_004bc1dc");

int inv_begin_char_constant_holds(void)
{
  const unsigned char *text = replayed_token_list_begin ? (const unsigned char *)replayed_token_list_begin[4] : scanned_token_begin + 16;
  unsigned int cell = replayed_token_list_begin ? 0 : *(const unsigned int *)(scanned_token_begin + 12);
  text += *text == 'L';
  return char_constant_cursor_begin == text + 1 && char_constant_quote_begin == *text && char_constant_next_cell_begin == cell && !string_char_state_begin;
}
