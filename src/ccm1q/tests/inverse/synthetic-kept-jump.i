/* a jump opt_fold 00441ae0 left unfolded after a conditional branch over it (opt_fold_kept_jump): its block held a
   statement of no code, `Dir = Dir` (the recorded example' BLE / BRA; the original compiler trace
   @expect kept_jumps 1 */
extern double p[4];
extern unsigned char out;
void kept_jump(void)
{
    unsigned char Dir;
    Dir = 0;
    if (p[1] > 0.0)
        Dir = Dir;
    else
        Dir |= 1;
    out = Dir;
}
