/* Inverse of pragma_minalign (00419f26), from its code: "(" expected (expect_pragma_open: a
   code not 0 given back); a token (mode 2): ")" (14) pushed back (push_back_token, the same
   token) and the default floor (set_alignment_floor 0: default_alignment_floor); a number (60)
   of one character 1, 2 or 4 that floor; another the message "invalid #pragma argument"
   (ccm_raw_template_message); then the close (expect_pragma_close) its value.  So the trace
   of those calls (the number's text) and the value are a member when the code run on them
   gives them, alignment_floor now the floor set (inv_pragma_minalign_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int alignment_floor_minalign __asm__("DAT_004bd594");
extern int default_alignment_floor_minalign __asm__("DAT_004ae818");
int inv_pragma_minalign_member(int value, const InvDriverCall *calls, int count)
{
  int k = 0, floor = -1;
  unsigned int first, second;
  if ( k >= count || calls[k].kind != INV_DRIVER_EXPECT_OPEN )
    return 0;
  if ( (short)calls[k].value )
    return count == 1 && (short)value == (short)calls[0].value;
  if ( ++k >= count || calls[k].kind != INV_DRIVER_SCAN_TOKEN || calls[k].b != 2 )
    return 0;
  first = calls[k].c & 0xff, second = (calls[k].c >> 8) & 0xff;
  if ( (short)calls[k].value == 14 )
  {
    unsigned int token = calls[k].a;
    if ( ++k >= count || calls[k].kind != INV_DRIVER_PUSH_BACK_TOKEN || calls[k].a != token )
      return 0;
    floor = default_alignment_floor_minalign;
  }
  else if ( (short)calls[k].value == 60 && !second && (first == '1' || first == '2' || first == '4') )
    floor = (int)(first - '0');
  if ( floor >= 0 && alignment_floor_minalign != floor )
    return 0;
  if ( ++k >= count || calls[k].kind != INV_DRIVER_EXPECT_CLOSE )
    return 0;
  return k + 1 == count && (short)value == (short)calls[k].value;
}
