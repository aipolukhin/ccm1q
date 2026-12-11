/* a block's last definition folded into its exit by fold_last 00444704: an operation in place (the recorded example
   `PRNTSCRN_EN = ~PRNTSCRN_EN; if ( PRNTSCRN_EN )`: NOT.B _PRNTSCRN_EN / BEQ) and an assignment (`x = y; if ( x )`)
   @expect folds_wrong 0
   @expect folds_checked 2 */
extern unsigned char PRNTSCRN_EN;
extern void f1(), f2();
int x, y;
void a(void)
{
    PRNTSCRN_EN = ~PRNTSCRN_EN;
    if ( PRNTSCRN_EN )
        f1();
    else
        f2();
}
void b(void)
{
    x = y;
    if ( x )
        f1();
    else
        f2();
}
