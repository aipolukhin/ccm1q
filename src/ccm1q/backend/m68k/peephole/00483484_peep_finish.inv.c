/* Inverse of peep_finish (00483484), from its code: peeplab(NULL, 0), which prints the
   window with no newline after its last stage (peep_abort_window(0)) and returns its value.

   inv_peep_finish: the parses of `text` as `state`'s window giving `value`
   (inv_peep_abort_window with newline_after_last 0); their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

double inv_peep_finish(const char *text, int value, int dangling, const char *texts, int state, InvWindowParse *parse)
{
  return inv_peep_abort_window(text, 0, dangling, texts, state, value, parse);
}
