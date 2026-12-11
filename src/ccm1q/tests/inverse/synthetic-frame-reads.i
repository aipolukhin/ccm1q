/* reads of frame variables of several types (the parameters on the stack, the recorded example `modf(dec_deg, deg)`:
   MOVE.L %+0xC(A0),-(A7) of `double *deg`; the recorded example `atof(s)` of `char *s`): each read's type the declaration's
   @expect frame_reads_wrong 0
   @expect frame_reads_checked 8 */
extern double modf();
extern double atof();
extern void take();
unsigned short gu;
void frame_reads(double x, double *deg, double *min, char *s, unsigned short u, short h, long l, unsigned char *b)
{
  *min = modf(x, deg);
  x = atof(s);
  take(deg, s, u, h, l, b);
  gu = u;
}
