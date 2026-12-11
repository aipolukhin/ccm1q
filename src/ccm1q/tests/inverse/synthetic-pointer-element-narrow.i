/* @expect preimage_print rtc td_p[1]
   Phase 12.2 task 12: a pointer's element read narrowed (the recorded example's `rtc.bcd_sec = td_p[1]`, MOVE.B 3(A0),_rtc):
   00489c3c's case 0x13 reads the element's low part in place, the address plus low_part_offset retyped a byte
   pointer; taken back as the element's read converted, not a wide read at the byte's address (traced:
   the original compiler trace */
struct R { unsigned char bcd_sec, bcd_min; };
extern struct R rtc;
extern unsigned short *td_p;
void pointer_element_narrow(void)
{
    td_p = (unsigned short *) 0xfffffd00;
    rtc.bcd_sec = td_p[1];
}
