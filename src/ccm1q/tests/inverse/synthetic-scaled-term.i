/* an index's scaled constant printed as a product term (the recorded example's `ad_buff[cnt_five + 1]`: inst's
   rule "{4*$r}(,{$l})" gives CMP.L 4*1(A5,D7.L*4),D0, the adapter's SDS debug records text 4(A5,D7.L*4)): the same code as
   as68000 evaluates it (lines_scaled_term)
   @expect scaled_term any */
extern long ad_buff[10];
extern long TILTX;
void sort_pass(void)
{
    int cnt_five;
    for (cnt_five = 0; cnt_five < 9; ++cnt_five)
        TILTX = ad_buff[cnt_five + 1] - ad_buff[cnt_five];
}
