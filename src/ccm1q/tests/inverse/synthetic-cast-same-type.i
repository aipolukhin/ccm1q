/* a function's address stored to an integer, its preimage printed with the source's one cast: the operand's conversion
   to the cast's own type (`signed` apart) is the cast's (parse_operator's inverse, print_cast_same_type; traced:
   the original compiler trace `(int) F` and `(int) (signed int) F` one tree at split_calls)
   @expect preimage_print K = (int) close_w */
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
