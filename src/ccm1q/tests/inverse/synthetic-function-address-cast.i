/* a function's address stored to an integer (the recorded example's `HWD.Key_Task_Pntr[0] = (int) example_symbol`, MOVE.L
   #_Close_Windows,_HWD+0x18): the source's cast; the implicit conversion retypes the symbol an integer in place, cached
   with the calls' symbols in a free data register (gen_function_address_cast, the original compiler trace
   @expect preimage_print K (int) ((signed int) close_w)|(int) close_w */
struct keys { int task[8]; };
extern struct keys K;
extern void close_w();
extern int remote;
void f(void)
{
    if (remote == 1) goto L1;
    close_w();
    goto L2;
    L1: ;
    close_w();
    L2: ;
    K.task[0] = (int) close_w;
}
