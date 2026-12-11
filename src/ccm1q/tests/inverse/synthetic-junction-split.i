/* the recorded example' case 0-3 end: `Dir |= 2;` (BSET #1,D7) then the copy of `Gdata.Line_Dir = Dir;` (MOVE.B D7,...)
   opt_tail's inverse took back after a junction (".R": the tail's code begun at split_tail's label, a statement of its
   own): the copy its own emission (split_calls_junction_root)
   @expect junction_splits 1 */
unsigned char G, sel;
void g(void);
void f(void)
{
    unsigned char Dir;
    Dir = sel;
    g();
    Dir |= 2;
    G = Dir;
    g();
}
