/* a narrowed shift's constant count (the recorded example `FifoAvail = NC[23] << 3`): ccm1q_construct_81_82
   converts the count to shift_count_type, so the constant has that kind (crunch's in-place rewrite needs the operands'
   classes equal: MOVE.B 0x17(A0),D7 / LSL.B #3,D7)
   @expect constant_kind any */
extern unsigned char *NC;
extern unsigned char out1;
extern unsigned short out2;
extern long out3;
void f(void)
{
    out1 = NC[23] << 3;
    out2 = NC[24] >> 2;
    out3 = out3 << 5;
}
