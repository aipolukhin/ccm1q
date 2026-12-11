/* a condition's value an assignment of a conditional expression (the recorded example's Count): remove_sides 00457e30
   gives each arm the assignment, bb_ebcc 00408da0 tests the condition's temporary (MOVE.B a,D7 / MOVE.B D7,D6 per arm,
   TST.B D6 at the join; traced: the original compiler trace
   @expect assigned_conditionals 1 */
struct Xfer { unsigned long a; unsigned long len; };
extern struct Xfer Ep3XferInfo;
struct Pkt { unsigned char pad[17]; unsigned char n; };
extern struct Pkt *pp;
extern void use(unsigned char);
void assigned_conditional(void)
{
    unsigned char Count;
    if ((Count = (Ep3XferInfo.len < pp->n) ? Ep3XferInfo.len : pp->n))
    {
        Ep3XferInfo.len -= Count;
        use(Count);
    }
}
