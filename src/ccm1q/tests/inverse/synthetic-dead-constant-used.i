/* fold_constants 004436fc's dead constant assignment given to a used variable (inv_fold_constants_dead_constants,
   switch fold_constants_dead_constant_used): `add = 0x8000` is read by nothing (add is written again before its first
   read), deadcode_removal drops it, the constant's owner made there orders the loads all the same; the rule's own
   choice is the unreferenced top, and the reading P12_DEAD_CHOICE may give add, a used local no web of which the
   entry's value reaches (the recorded example's `add = APP_START`, the owner that orders extend_lives' owners)
   @expect fold_dead_constant 0x8000
   @expect fold_dead_forced add */
extern int g;
extern unsigned short *q;
void used_dead(void)
{
    unsigned short *top;
    unsigned short *add;
    unsigned short n;
    asm(" MOVE.W #0x2700,SR");
    add = (unsigned short *) 0x8000;
    n = 0;
    do {
        n++;
        *(unsigned short *) 0x8aaa = 0xaa;
        *(unsigned short *) 0x8000 = 0x30;
        *(unsigned short *) 0x8aaa = 0x80;
        *(unsigned short *) 0x8000 = 0x31;
        *(unsigned short *) 0x8aaa = 0x55;
        *(unsigned short *) 0x8000 = 0x32;
        for (add = q; *add; add++)
            *add = n;
    } while (n < 5 && g);
}
