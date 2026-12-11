/* a byte pointer's element read (the recorded example `FifoAvail = NC[23] << 3`): construct_72 converts the
   pointer for the address arithmetic (flag 4, class 0x0b), the code computed in the destination's register
   @expect pointer_sum any */
unsigned char *NC;
unsigned char B;
extern void g(int);
void f(void)
{
    register unsigned char FifoAvail;
    FifoAvail = NC[23] << 3;
    g(FifoAvail);
}
void h(void)
{
    B = NC[25];
}
