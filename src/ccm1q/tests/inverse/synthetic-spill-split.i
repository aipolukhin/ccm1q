/* an operand spilled across a later call whose argument is computed between (the recorded example): crunch's
   ccm_spill_all_temporaries 004211db stores it to a frame slot, the store the end of an emission (split_calls_spill_store)
   @expect spill_splits 2 */
extern unsigned char bcd_hex(unsigned char);
struct R { unsigned char s, m, h; } rtc;
long t;
void f1(void)
{
    t = (bcd_hex(rtc.h) * 3600L + bcd_hex(rtc.m) * 60 + bcd_hex(rtc.s)) * 1000;
}
