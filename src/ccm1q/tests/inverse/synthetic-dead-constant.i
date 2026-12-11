/* fold_constants 004436fc's dead constant assignment (inv_fold_constants_dead_constants): `add = 0x8000` is read by
   nothing, the assignment dies (add `unused`), but the constant's expression owner was made there, before the loop's
   reads of 0x8AAA; the two cached constants tie in the allocation's order (equal counts, statements), so 0x8000 is loaded
   first though 0x8AAA is read first (an asm function: the unreferenced add gets a register over its scope,
   alloc_reg_scope 00403013, no D0 record): read back as the lost assignment of 0x8000 (the recorded example; traced:
   the original compiler trace analysis/phase12/traces/dead-constant-v1.txt; switch fold_constants_dead_constant)
   @expect fold_dead_constant 0x8000 */
extern int g;
void with_dead(void)
{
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
    } while (n < 5 && g);
}
