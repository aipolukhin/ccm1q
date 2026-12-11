/* a narrowed negation and complement under an assignment's conversion (the recorded example `*p = (unsigned char)
   -checksum`: NEG.B then CLR.W / MOVE.B, where `-checksum` is NEG.W): the cast is the source's
   @expect narrow_cast any (unsigned char) (- */
extern short sp;
extern unsigned char sc;
void narrow_neg(void)
{
    sp = (unsigned char) -sc;
}
