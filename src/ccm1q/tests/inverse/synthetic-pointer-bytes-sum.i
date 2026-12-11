/* a structure pointer plus bytes (the recorded example's `Next_Recall_Grav_Rec = pt + pt->Rec_Length`, MOVEQ.L #0,D0 /
   MOVE.W 2(A5),D0 / ADD.L A5,D0): the integer unscaled, the char pointer's sum cast back (print_pointer_sum_bytes,
   the original compiler trace pointer_bytes_sum)
   @expect preimage_print q (char *) p + */
struct G { unsigned short Rec_ID; unsigned short Rec_Length; char pad[58]; };
extern struct G *p, *q;
void f(void)
{
    q = (struct G *)((char *)p + p->Rec_Length);
}
