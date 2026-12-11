/* a half-width product of two unsigned chars (the recorded example `temp = XSize * YSize`: CLR.W D0 / MOVE.B .. / CLR.W D1 / MOVE.B
   D3,D1 / MOVE.W D1,D2 / MULU.W D0,D2): the conversions empty in the code, none stacked (00489c3c)
   @expect conversion_chain any */
unsigned char ys;
int g;
void f(register unsigned char xs)
{
    register int temp;
    temp = xs * ys;
    g = temp;
}
