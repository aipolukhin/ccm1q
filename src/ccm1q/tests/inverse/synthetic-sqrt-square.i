/* a square through opt_freq's temporary of the variable's address: MOVE.L A5,-(A7) twice for __muld, then __subd and
   sqrt (the recorded example 34.0; the original compiler trace
   @expect first_preimage DCN sqrt(-(DSN * DSN) */
extern double sqrt(double);
double DSOLN, DSI, DSN, DCN, DX, DY;
void square(void)
{
    DSN = DSOLN * 0.08968 / DSI;
    DCN = sqrt(1.0 - DSN * DSN);
    DX = DSN * DCN;
    DY = DSN / DCN;
}
