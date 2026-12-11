/* example_symbol's remaining tail class: an original switch-case goto
   reaches the final queue operation, while three other cases had their own
   queue-and-increment copies. opt_tail merges those copies; the original
   conditional dispatch edge must retain its target. Diagnostic known C only.
   @expect tails 2 */
struct Dialog { int task[60]; unsigned char index; };
extern struct Dialog h;
extern unsigned char key, selected;
extern void action1(void), action2(void), action3(void), action4(void), next_page(void);
void f(void)
{
    switch (selected) {
    case 0:
        for (;;) {
            switch (key) {
            case 1: action1(); break;
            case 37: goto common;
            }
            action2();
        }
    case 1:
        action1();
        h.task[h.index] = (int) next_page;
        h.index++;
        break;
    case 5:
        h.task[h.index] = (int) action4;
        h.index++;
        break;
    case 2:
        action2();
        h.task[h.index] = (int) next_page;
        h.index++;
        break;
    case 3:
        action3();
        h.task[h.index] = (int) next_page;
        h.index++;
        break;
    case 4:
        action4();
    common:
        h.task[h.index] = (int) next_page;
        h.index++;
    }
}
