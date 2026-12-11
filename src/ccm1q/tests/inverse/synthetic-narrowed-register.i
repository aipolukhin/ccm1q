/* an int register variable read at a byte's width (gen_narrowed_register_read): the source's `(unsigned char) temp`,
   crunch's register_class_conversion in place, MOVEQ #0,D0 / MOVE.B D7,D0 (the recorded example's hex_bcd arguments;
   the original compiler trace
   @expect register_home temp
   @expect preimage_print y (unsigned char) temp */
extern int y, z, w;
extern void g();
void narrowed_register(int t)
{
    int temp;
    temp = t / 3600000;
    g();
    y = (unsigned char) temp;
    g();
    z = temp * 3;
    w = temp + t;
}
