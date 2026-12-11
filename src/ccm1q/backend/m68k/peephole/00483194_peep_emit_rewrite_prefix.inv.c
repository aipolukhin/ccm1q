/* Inverse of peep_emit_rewrite_prefix (00483194), from its code: before peepins writes a
   rewrite, the window's kept part is printed by peep_window_state, each stage's
   peep_put_stage value giving the next stage its newline before the label:

     3       the MOVE.W line, stages 1, 2, 3
     5       the SUBQ.W line's label field (peep_put_label_field: a newline first when a
             label is dangling), stage 4 (newline before: the field is nonempty), stage 5
     8       the field, stage 4 (its value dropped), a tab and peep_window_text_7,
             stages 7, 8
     11      the MOVE.L line, stage 10
     20      the MOVE.L pair line, stage 20
     others  the MOVE.W line, stages 1, 2, 6

   and peep_label_dangling becomes the last stage's value, which it returns.

   inv_peep_emit_rewrite_prefix: the parses of `text` as the kept part of `state`'s window
   (6 stands for the states the code does not name) with the window texts `texts` and the
   dangling flag (inv_peep_abort_window_parse: the line or field, the stages chained by their values);
   their number, `value` the value required (-1 any).  States 5, 8 print the line only to
   its first tab: the parse's line is that field. */
#include "ccm1q_raw.h"
#include "inverse.h"

#define clear_item inv_peep_abort_window_item

int inv_peep_prefix_items(int dangling, const char *texts, int state, InvWindowParse *parse)
{
  /* the branches: a line or a field, the stages (newline before from the item before) */
  int items = 0, stages = state == 11 || state == 20 ? 1 : state == 5 ? 2 : 3, k;
  if ( state == 5 || state == 8 )
  {
    clear_item(&parse->item[items], INV_WINDOW_FIELD);
    parse->item[items].dangling = dangling != 0, parse->item[items++].max = 254;
  }
  else
    clear_item(&parse->item[items], INV_WINDOW_LINE), parse->item[items++].max = 255;
  for ( k = 0; k < stages; ++k )
  {
    if ( state == 8 && k == 1 )
    {
      inv_peep_tab_text(texts, INV_TEXT_7, parse->tab_text[0]);
      clear_item(&parse->item[items], INV_WINDOW_TEXT), parse->item[items++].text = parse->tab_text[0];
    }
    clear_item(&parse->item[items], INV_WINDOW_STAGE);
    parse->item[items++].newline_before = k > 0 || state == 5 || state == 8;
  }
  return parse->items = items;
}

double inv_peep_emit_rewrite_prefix(const char *text, int dangling, const char *texts, int state, int value, InvWindowParse *parse)
{
  int n = (int)strlen(text);
  parse->text = text, parse->n = n, parse->value = value, parse->accept = 0;
  if ( n > INV_WINDOW_TEXT || (state != 3 && state != 5 && state != 8 && state != 11 && state != 20 && state != 6) )
    return 0;
  inv_peep_prefix_items(dangling, texts, state, parse);
  return inv_peep_abort_window_parse(parse);
}
