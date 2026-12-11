/* Inverse of copy_token_name (0041a8da), from its code: with a saved token (DAT_004b73dc)
   current_function_name (DAT_004be4e0) its text (+0x10) by strncpy of 256, the value the
   name; else the token's (DAT_004a2e1c) text (+0x10) copied (strcpy) and its continuation
   cells (+0x0c, by +0; text +4) appended (strcat) while they fit 255 characters, the first
   that does not appended in part (strncat of what is left), the value the name then, else
   0.  So the name's bytes before are lost (any); now they are that text and the value
   that rule's (inv_copy_token_name_holds, the text built by the same str* calls: 1 when
   so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char function_name_copy[256] __asm__("DAT_004be4e0");
extern const unsigned char *saved_token_copy __asm__("DAT_004b73dc");
extern const unsigned char *token_copy __asm__("DAT_004a2e1c");
static char text[512];
int inv_copy_token_name_holds(const char *value)
{
  const char *expected = 0;
  const unsigned int *cell;
  if ( saved_token_copy )
  {
    strncpy(text, *(const char *const *)(saved_token_copy + 16), 256);
    return value == function_name_copy && !memcmp(text, function_name_copy, 256);
  }
  strcpy(text, (const char *)(token_copy + 16));
  for ( cell = *(const unsigned int *const *)(token_copy + 12); cell; cell = (const unsigned int *)cell[0] )
  {
    unsigned int room = 255 - strlen(text);
    if ( strlen((const char *)(cell + 1)) > room )
    {
      strncat(text, (const char *)(cell + 1), room), expected = function_name_copy;
      break;
    }
    strcat(text, (const char *)(cell + 1));
  }
  return value == expected && !strcmp(text, function_name_copy);
}
