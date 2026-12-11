/* Inverse of copy_number_token_text (0041a9bd), from its code: identifier_text the replayed
   token's text by strncpy of 256 (replayed_token_list), else the scanned token's text and
   its spilled cells' texts after it while they fit in 255 characters, the last one cut there
   ("numeric token overflows buffer").  So identifier_text before is lost (any): the text
   after is that one (inv_copy_number_token_text_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char identifier_text_copy_number[256] __asm__("DAT_004be4e0");
extern const unsigned int *replayed_token_list_copy_number __asm__("DAT_004b73dc");
extern const unsigned char *scanned_token_copy_number __asm__("DAT_004a2e1c");
int inv_copy_number_token_text_holds(void)
{
  static char want[512];
  const unsigned int *cell;
  size_t n, room;
  if ( replayed_token_list_copy_number )
  {
    strncpy(want, (const char *)replayed_token_list_copy_number[4], 256);
    return !memcmp(want, identifier_text_copy_number, 256);
  }
  strncpy(want, (const char *)scanned_token_copy_number + 16, 255), want[255] = 0;
  for ( cell = *(const unsigned int *const *)(scanned_token_copy_number + 12); cell; cell = (const unsigned int *)cell[0] )
  {
    n = strlen(want), room = 255 - n;
    if ( strlen((const char *)(cell + 1)) > room )
    {
      strncat(want, (const char *)(cell + 1), room);
      break;
    }
    strcat(want, (const char *)(cell + 1));
  }
  return !strcmp(want, identifier_text_copy_number);
}
