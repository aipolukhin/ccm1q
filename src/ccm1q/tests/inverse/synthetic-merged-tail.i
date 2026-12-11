/* opt_tail 0047d3a0's merged tail read by several predecessors (the recorded example: `x = strlen(s); show(c - x, ...)`
   at the end of three cases, the last push and the call one tail): find_extent 0047ddb4 merges the same trees only
   (expressions_equal 00484919: a VARIABLE the same symbol), so the core's copies of the tail read one variable (rule
   1t, owners_merged_tail; trace analysis/phase12/traces/merged-tail-v1.txt)
   @expect owners_merged_tail 2 */
extern int strlen();
extern int sprintf();
extern void show();
extern int sel;
extern char T1[], T2[], T3[], G[];
void merged_tail(void)
{
    int a;
    int b;
    switch (sel) {
    case 1:
        b = sprintf(G, T1);
        show(30 - b, 40, G);
        a = strlen(T1);
        show(30 - a, 88, T1);
        break;
    case 2:
        a = strlen(T2);
        show(30 - a, 112, T2);
        break;
    default:
        a = strlen(T3);
        show(30 - a, 192, T3);
        break;
    }
}
