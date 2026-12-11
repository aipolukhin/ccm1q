/* @expect preimage_print free_memory ((unsigned short *) LastLineHeader) + 14
   Phase 12.2 task 12: a pointer sum over another pointer type's value (the recorded example's `(unsigned short *)
   LastLineHeader + 14`, +0x1C over a structure of 28 bytes: MOVEQ.L #0x1C,D0 / ADD.L _LastLineHeader,D0):
   construct_72 0040d422 scales by the pointee of the operand's own type, so the sum's scale is its cast's (traced:
   the original compiler trace */
struct L { unsigned short w[14]; };
extern unsigned short *free_memory;
extern struct L *LastLineHeader;
void pointer_sum_cast(void)
{
    free_memory = (unsigned short *) LastLineHeader + 14;
}
