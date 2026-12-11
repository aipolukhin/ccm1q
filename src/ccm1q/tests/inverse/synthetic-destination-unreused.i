/* an assignment's destination register is never the value the reuse list says it holds (crunch_destination_unreused):
   crunch_node_operands 004250d5 crunches an assignment's left with request flag 16, find_reused_register 00484db6 no
   search: MOVE.L D1,D0 with D0 holding fx is no store to fx (the recorded example, the recorded example;
   the original compiler trace
   @expect reused_destinations 1 */
long fx, fy, fz;
extern void use(long v);
void destination2(void)
{
    fx = fy / 10;
    use(fx * 100);
}
