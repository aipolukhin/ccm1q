/* one global index read twice in a product of array elements (crunch_tracked_in_lines): MOVE.L (A5),D0 once, both
   helper operands pushed as 0(A4,D0.L*8), the second index the register the first one's load left
   (find_reused_register; the recorded example 8, 19, 30; the original compiler trace
   @expect condition_known any */
double H_ZoneB[8], hsqr;
int comp;
extern void Transfer(void);
void zone(void)
{
    for (comp = 0; comp < 4; ++comp)
        if (H_ZoneB[comp] * H_ZoneB[comp] > hsqr)
            Transfer();
}
