/* a commutative product computed into a variable's register (the recorded example's temp = XSize * i_3 - 1): crunch's destination
   form keeps the operands' order (the third opcode == 51 branch, no swap; the original compiler trace
   so the code's MOVEQ #0,D6 / MOVE.B X,D6 / MULU.L D7,D6 is X * i: the parameter's widened read (the harness's _t_1)
   the left operand, the other register (the harness's data registers all temp's home) the right
   @expect register_home temp
   @expect preimage_print D6 _t_1 * temp */
extern void f(int);
extern char *img;
void value_first(unsigned char X)
{
    int i, temp;
    for (i = 0; i < 9; i++) { temp = X * i - 1; f(img[temp]); f(img[temp + 1]); }
}
