/* a store through a global pointer's post-increment (inst_written_back, absorb_increment_regular): MOVE.L (A3),A0 /
   MOVE.L g1,(A0)+ / MOVE.L A0,(A3), inst's written back load (0044db64 at 783-806) and absorb_increment's regular
   form 72(52(raw_pt, 4), -4) (0046922f); the front end's own statement and `raw_pt += 1` after it
   (the recorded example 50-53; the original compiler trace
   @expect preimage_print raw_pt *raw_pt = g1 */
extern long *raw_pt;
extern long g1;
void postinc(void)
{
    *raw_pt++ = g1;
}
