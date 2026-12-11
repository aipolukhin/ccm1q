/* a float returned in memory (dofunc 00445424 at 405-411 and 829-836: the result register A1 spilled at the entry,
   the value copied through it at the exit; statement 00411a57's make_address_node of the return's value) and an int
   op-assignment of a double (split_compound_assignment 0044f8ea after inst's no rule; the left's value reused in D0 by
   crunch's split_constant_compound_assignments, inst's last gasp spilling it): the recorded example's shapes
   (traced: the original compiler trace analysis/phase12/traces/mixed-compound-v1.txt)
   @expect return_memory_rows 1
   @expect return_memory_text TOTAL
   @expect mixed_compound time += 86400000.0 */
extern int time;
extern float TOTAL;
float memory_return(int a)
{
    time = a - 3;
    if (time < 0)
        time += 86400000.0;
    return TOTAL;
}
