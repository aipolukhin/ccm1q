/* 0043e553/00489c3c: identical low-byte access, with AB union members.
   @expect front_statement out out = (unsigned char) x.b[1]
   @expect front_statement signed_view signed_view = (unsigned char) (unsigned char) y.word
   @expect front_statement volatile_view volatile_view = (unsigned char) z.word
 */
union Coord { unsigned char b[2]; short word; };
union SignedCoord { signed char b[2]; short word; };
int out, signed_view, volatile_view;
void f(short n)
{
    union Coord x;
    union SignedCoord y;
    volatile union Coord z;
    x.word=n;
    y.word=n;
    z.word=n;
    out=(unsigned char)x.word;
    signed_view=(unsigned char)y.word;
    volatile_view=(unsigned char)z.word;
}
