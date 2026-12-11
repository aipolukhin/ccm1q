/* an integer constant assigned to a pointer, cached by opt_freq in a data register (the recorded example's 0x480000: `MOVE.L
   #0x480000,D6` / `MOVE.L D6,A4`): the source's explicit cast, the integer's class kept (convert_for_address 00489c15,
   flag 4); the assignment's own conversion would give the constant an address register, so the store's
   preimage is the cast (the original compiler trace
   data_temp_constant.c, analysis/phase12/traces/data-temp-constant-v1.txt)
   @expect temporary_register D6
   @expect address_home p A4
   @expect preimage_print A4 p = (unsigned short *) 0x480000|p = (unsigned short *) 4718592u */
extern void f(unsigned short *);
extern unsigned short *q;
void explicit_cast(void)
{
    unsigned short *p, *r;
    int m;
    p = (unsigned short *) 4718592;
    for (m = 0; m < 4; m++)
        for (r = q; r != 4718592; ++r)
            *p++ = *r;
    f(p);
}
