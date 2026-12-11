/* 0043e553's array member and 0048b806's first byte; signedness and
   volatile removal are distinct reads, not identity accesses.
   @expect front_statement out out = x.b[0]
   @expect front_statement different different = *((unsigned char *) &y)
   @expect front_statement unqualified unqualified = *((unsigned char *) &z)
 */
union Coord { unsigned char b[2]; short word; };
union SignedCoord { signed char b[2]; short word; };
int out, different, unqualified;
void f(short n)
{
    union Coord x;
    union SignedCoord y;
    volatile union Coord z;
    x.word=n;
    y.word=n;
    z.word=n;
    out=*((unsigned char *)x.b);
    different=*((unsigned char *)y.b);
    unqualified=*((unsigned char *)z.b);
}
