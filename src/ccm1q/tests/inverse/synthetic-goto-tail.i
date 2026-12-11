/* an if / else-if chain whose arms end in the same statement: opt_tail merges arm 1's `plot_cursor = 0` into arm 3's
   (arm 1's jump over its else then the merged block's), arm 2's `plot_cursor = maxdat` into arm 4's (a conditional
   tail); the join reading puts arm 3's copy at arm 1's if / else's join, its own jump a goto past arm 4
   (the recorded example; traced: the original compiler trace opt_tail_goto_tails)
   @expect tails 1
   @expect conds 1 */
int plot_cursor; unsigned char kbd_buff[4]; void S(void);
void f(int maxdat)
{
  if (kbd_buff[0] == 11) {
    plot_cursor++;
    if (plot_cursor >= maxdat) plot_cursor = 0;
  } else if (kbd_buff[0] == 19) {
    if (plot_cursor == 0) plot_cursor = maxdat;
    else plot_cursor--;
  } else if (kbd_buff[0] == 12) {
    plot_cursor += 10;
    if (plot_cursor >= maxdat) plot_cursor = 0;
  } else {
    plot_cursor -= 10;
    if (plot_cursor <= 0) plot_cursor = maxdat;
  }
  S();
}
