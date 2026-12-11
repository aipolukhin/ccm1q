/* a structure pointer moved by bytes (the recorded example: Next_Recall_Grav_Rec advanced by its record's Rec_Length,
   MOVEQ.L #0,D0 / MOVE.W 2(A0),D0 / ADD.L D0,(A4)): the integer unscaled, so not `p += n` (scaled by the structure's
   size, MULU.W #0x3E) but the char pointer's sum, opt_fold's ADD_ASSIGN of it (print_pointer_assign_bytes,
   the original compiler trace
   @expect preimage_print p (char *) p + */
struct G { unsigned short Rec_ID; unsigned short Rec_Length; char pad[58]; };
extern struct G *p;
void f(void)
{
    p = (struct G *)((char *)p + p->Rec_Length);
}
