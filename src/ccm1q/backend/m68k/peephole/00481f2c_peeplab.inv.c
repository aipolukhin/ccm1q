/* Inverse of peeplab (00481f2c), from its code: a statement label (is_statement_label of
   its first `length` characters) fed while peepins holds a window goes into the window's
   last stage label (strncpy, at most 16 characters: more is an internal error) and the
   value is 0; when that label is already taken the window is printed (peep_abort_window(1))
   and the value is 1, as it is with no window (state 0: nothing printed; another state: an
   internal error).  Any other text prints the window (peep_abort_window(1)), value 1;
   NULL prints it with no newline after (peep_abort_window(0)) and gives its value.

   inv_peeplab: the preimages of `kind` with the window of `state` before, from the text
   printed, the value, the dangling flag before, the state after and the last stage's
   label after; their number.  STORED: the label after, one; NO_WINDOW: one (the label is
   the caller's); the window printed: the parse (LABEL_TAKEN: its last stage labelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int statement_label(const char *text)
{
  int n, digit;
  for ( n = 0; text[n]; ++n )
    ;
  return n <= 16 && inv_statement_label_number(text, n, &digit) >= 0;
}

double inv_peeplab(const char *text, int value, int dangling, int state_after, const char *label_after, const char *texts, int kind, int state,
                   InvWindowParse *parse)
{
  int stages = inv_peep_window_stages(state), n = 0;
  while ( text[n] )
    ++n;
  switch ( kind )
  {
    case INV_PEEP_FED_STORED:
      return !value && !n && state == state_after && stages && statement_label(label_after);
    case INV_PEEP_FED_NO_WINDOW:
      return value == 1 && !n && !state_after && !state;
    case INV_PEEP_FED_LABEL_TAKEN:
      if ( value != 1 || state_after || !stages )
        return 0;
      parse->text = text, parse->n = n, parse->value = -1, parse->accept = 0;
      parse->item[inv_peep_abort_items(1, dangling, texts, state, parse) - 1].labelled = 1;
      return n <= INV_WINDOW_TEXT ? inv_peep_abort_window_parse(parse) : 0;
    case INV_PEEP_FED_NOT_LABEL:
      return value == 1 && !state_after ? inv_peep_abort_window(text, 1, dangling, texts, state, -1, parse) : 0;
    case INV_PEEP_FED_NONE:
      return !state_after ? inv_peep_abort_window(text, 0, dangling, texts, state, value, parse) : 0;
    default:
      return 0;
  }
}
