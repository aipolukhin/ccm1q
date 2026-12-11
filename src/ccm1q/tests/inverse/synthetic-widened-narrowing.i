/* @expect preimage_print b b = Y & 0xFF
   @expect register_home Y
   Phase 12.2 task 12: a register variable's whole read narrowed (MOVE.W D7,D0 / MOVE.B D0,_b): backend_convert_expression_type
   00489c3c narrows a direct cast or an assignment's conversion in place (case 0x13, MOVE.B D7,_b), so the kept
   CONVERT(char, the read) is case 0x19's, the source's `(char) (int) Y` (the recorded example's `b1[X] = (char) (Y & 0xff)`;
   traced: the original compiler trace */
extern unsigned short recv(void);
extern char b;
extern int n;
void widened_narrowing(void)
{
    register unsigned short Y;
    Y = recv();
    b = (char) (Y & 0xff);
    n = Y;
}
