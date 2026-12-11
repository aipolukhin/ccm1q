/* an opt_freq temporary of an expression (the recorded example: `(unsigned long)add | 0xAAA` three times, its value in A4: MOVE.L
   #0xAAA,D0 / MOVE.L A1,D1 / OR.L D1,D0 / MOVE.L D0,A4 then MOVE.W #..,(A4)): the temporary's assignment its own action
   @expect temporary_splits 1 */
void f(unsigned short *add, unsigned char sector)
{
    add = (unsigned short *)((unsigned long)add & 0xFFFFF000);
    if ( sector )
    {
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0xAAAA;
        *(unsigned short *)((unsigned long)add | 0x554) = 0x5555;
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0x8080;
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0xAAAA;
    }
}
