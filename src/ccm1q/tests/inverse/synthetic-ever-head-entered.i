/* statement_for_ever_head_entered (the recorded example's shape): a busy wait's exit branching to the next statement, the head
   of a for (;;)
   @expect fors f 1
*/
unsigned char kbd_index; int step; void g(int); void h(void);
void f(void)
{
    step = 0;
    kbd_index = 255;
    while (kbd_index != 37 && kbd_index != 38);
    for (;;) {
        if (kbd_index == 37) break;
        g(step);
        step++;
    }
    h();
}
