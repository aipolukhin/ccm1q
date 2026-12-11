/* Inverse of peepcmts (004826fc), from its code: a comment fed while peepins holds a window
   is appended to the last stage's comments when both fit in 511 characters (value 1);
   otherwise the window is printed (peep_abort_window(0)) and the value is 0, as it is with
   no window (state 0; another state is an internal error).

   inv_peepcmts: the preimages of `kind` with `state`'s window before, from the text
   printed, the value, the dangling flag before, the state after and the last stage's
   comments after; their number.  STORED: any end of the comments after is the comment
   (the rest: the comments before), length + 1 of them, member k the split at k; NO_WINDOW:
   one; FULL: the window's parse (the comment, the caller's, at least 512 minus the last
   stage's comments long). */
#include "ccm1q_raw.h"
#include "inverse.h"

double inv_peepcmts(const char *text, int value, int dangling, int state_after, const char *comments_after, const char *texts, int kind, int state,
                    InvWindowParse *parse)
{
  int stages = inv_peep_window_stages(state), c = 0;
  while ( comments_after[c] )
    ++c;
  switch ( kind )
  {
    case INV_PEEP_FED_STORED:
      return value == 1 && !text[0] && state == state_after && stages && c < 512 ? c + 1 : 0;
    case INV_PEEP_FED_NO_WINDOW:
      return !value && !text[0] && !state_after && !state;
    case INV_PEEP_FED_FULL:
      return !value && !state_after && stages ? inv_peep_abort_window(text, 0, dangling, texts, state, -1, parse) : 0;
    default:
      return 0;
  }
}
