/* Inverse of next_option_string (00418b60), from its code: the string at the options
   cursor DAT_004a27a0 given (none when empty), the cursor moved past its end.  So the
   cursor before is the value (or, for none, the cursor now less one, an empty string), the
   cursor now right after the value's end (inv_next_option_string: 1 and the cursor before
   in *before when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *option_cursor_next __asm__("DAT_004a27a0");
int inv_next_option_string(const char *value, const char **before)
{
  if ( value )
  {
    if ( !*value || option_cursor_next != value + strlen(value) + 1 )
      return 0;
    *before = value;
    return 1;
  }
  if ( option_cursor_next[-1] )
    return 0;
  *before = option_cursor_next - 1;
  return 1;
}
