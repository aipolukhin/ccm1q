/* a double member pushed through a loaded structure pointer (the recorded example's `fabs(pHSurvey->Longitude)`:
   MOVE.L _pS,A0 / MOVE.L 0x88(A0),-(A7) / MOVE.L 0x84(A0),-(A7), the first half's "0x84+4(A0)" folded): one push's
   halves where the pointee has a double there (split_calls_loaded_halves), else split.  The whole action generated
   with fabs's call unsplit inside it (crunch_inline_call); without the rule the halves are split, wrong twice
   @expect halves_wrong 0
   @expect halves_checked 2 */
struct S { char pad[132]; double Longitude; double Latitude; int a, b; };
extern struct S *pS;
extern double fabs(double);
extern void two(int, int);
extern void show(double);
void loaded_halves(void)
{
    show(fabs(pS->Longitude));
    show(fabs(pS->Latitude));
    two(pS->a, pS->b);
}
