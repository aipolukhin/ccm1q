/* Inverse of peepcmtc (00482891), from its code: a comment character fed while peepins
   holds a window is appended to the last stage's comments when they have room (under 511
   characters); otherwise the window is printed (peep_abort_window(0)) when it is full, and
   the character is printed to asm_output, as it is with no window (state 0; another state
   is an internal error).  (A NUL character appends and prints nothing: not inverted.)

   inv_peepcmtc: the preimages of `kind` with `state`'s window before, from the text
   printed, the dangling flag before, the state after and the last stage's comments after;
   their number.  The character is the comments' last (STORED) or the text's last;
   FULL: the window's parse of the text before it, its last stage holding 511 characters. */
#include "ccm1q_raw.h"
#include "inverse.h"

double inv_peepcmtc(const char *text, int dangling, int state_after, const char *comments_after, const char *texts, int kind, int state,
                    InvWindowParse *parse)
{
  int stages = inv_peep_window_stages(state), n = 0, c = 0;
  while ( text[n] )
    ++n;
  while ( comments_after[c] )
    ++c;
  switch ( kind )
  {
    case INV_PEEP_FED_STORED:
      return !n && state == state_after && stages && c >= 1 && c <= 511;
    case INV_PEEP_FED_NO_WINDOW:
      return n == 1 && !state_after && !state;
    case INV_PEEP_FED_FULL:
      if ( !n || state_after || !stages || n - 1 > INV_WINDOW_TEXT )
        return 0;
      parse->text = text, parse->n = n - 1, parse->value = -1, parse->accept = 0;
      parse->item[inv_peep_abort_items(0, dangling, texts, state, parse) - 1].comments_least = 511;
      return inv_peep_abort_window_parse(parse);
    default:
      return 0;
  }
}
