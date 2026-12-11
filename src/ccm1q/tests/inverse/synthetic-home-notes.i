/* genblk 004479d4's home notes (action kind 10, class 1): a binding's run of statements by index starts with its
   variable's note, and the note drops the register's reuse entries (backend_invalidate_register_mask 00483cf4).
   the recorded example's shape: FifoAvail dead along the then arm (its return), its D7 note again at the else
   arm's label drops D0 = (unsigned) FifoAvail, which the branch's snapshot restored: the arm loads it again
   (genblk_home_note_invalidate, the original compiler trace
   @expect home_notes 3 */
struct xfer { unsigned char *pPkt; unsigned int len; unsigned char LastPktFull; };
extern struct xfer Ep4XferInfo;
extern unsigned char *q;
unsigned char f(void)
{
    register unsigned int len;
    register unsigned char FifoAvail;
    len = Ep4XferInfo.len;
    FifoAvail = *q << 3;
    if (len < FifoAvail) {
        Ep4XferInfo.pPkt += len;
        Ep4XferInfo.len = 0;
        Ep4XferInfo.LastPktFull = 0;
        return 0;
    }
    Ep4XferInfo.pPkt += FifoAvail;
    Ep4XferInfo.len -= FifoAvail;
    return 1;
}
