/* the reuse list's first entry of a register (codexp_reuse_first_entry): the recorded example's `MOVE.L A5,D1` for the OR tracks
   D1 as A5's constant (trkreg 004845e0 with A5's entry, dupflg 0) and then as the register read itself (dupflg 1, pushed
   last: the list's head); the next statement's `(long) source` (REG A5) is load 0044d0f0's register node, which
   reuse_register_matches 00485536 compares with D1's first entry only: OR.L D1,D0, no load
   (the original compiler trace
   @expect reused_register 1 13 */
typedef unsigned short WORD;
typedef unsigned char BYTE;
void f(void)
{
    register WORD *ram_p;
    register BYTE *source;
    source = (BYTE *) 0x408000;
    ram_p = (WORD *) (0xAAA | (long) source);
    *ram_p = 0xAAAA;
    *(WORD *) (0x554 | (long) source) = 0x5555;
    *ram_p = 0x8080;
}
