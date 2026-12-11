/* a float element through a declared float pointer member stored to a float (the recorded example `DLo =
   HWD.Num_Range_Lo[*HWD.Cursor / 9]`, MOVE.L (A0),%-..(A7)): the move is the declared float's
   (make_assignment_declared_source)
   @expect preimage_print DLo DLo = HWD.Num_Range_Lo[ */
struct Hw { long pad[4]; float *Num_Range_Lo; int *Cursor; };
extern struct Hw HWD;
extern float DLo;
void element(void)
{
    DLo = HWD.Num_Range_Lo[*HWD.Cursor / 9];
}
