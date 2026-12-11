/* an integer cast to the destination's own size as an assignment's value printed without the cast,
   `rtc.bcd_sec = td_p[1]` (parse_operator's inverse, print_assign_narrow_bare: the assignment's conversion narrows the
   read itself, one tree; traced: the original compiler trace
   @expect preimage_print rtc rtc.bcd_sec = td_p[1] */
struct rtc_stru { unsigned char bcd_sec, bcd_min; } rtc;
unsigned short *td_p;
void a1(void) { rtc.bcd_sec = td_p[1]; }
