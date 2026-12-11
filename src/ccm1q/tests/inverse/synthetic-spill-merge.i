/* operands spilled across a later call (the recorded example `TD = (bcd_hex(h) * 3600 + bcd_hex(m) * 60 + bcd_hex(s)) * 1000`):
   the spilled left operand's temporary merged back at its one reader, on the left (spill_all_temporaries_merge,
   spill_all_temporaries_order)
   @expect spill_merge 1 */
extern unsigned char bcd_hex(unsigned char);
struct R { unsigned char s, m, h; } rtc;
long t;
void f1(void)
{
    t = (bcd_hex(rtc.h) * 3600L + bcd_hex(rtc.m) * 60 + bcd_hex(rtc.s)) * 1000;
}
