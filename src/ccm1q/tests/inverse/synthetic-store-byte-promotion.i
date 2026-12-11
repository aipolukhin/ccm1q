/* @expect front_statement out out = (h << 3) - off
   @expect front_statement called called = take((short) h << 3)
   @expect front_statement integer_out integer_out = (value << 2) + 387 << 3
   @expect front_statement call_out call_out = get_integer()
   @expect front_statement guarded guarded = (short) value >> 2
   @expect front_statement data data.length = data.raw + 62
   @expect front_statement text text[0] = j
   @expect front_statement voldata voldata.length = (unsigned short) voldata.raw + 62
   @expect front_statement geometry geometry = (unsigned short) *((unsigned short *) (((char *) &help) + 2)) * 11 + 83
   @expect front_only yes
   A store narrows its arithmetic; a promoted short formal does not.
 */
extern short out;
extern int take(short);
extern int get_integer(void);
short integer_out, guarded;
unsigned short call_out;
int called;
void f(unsigned char h,unsigned char off)
{
    out=((short)h<<3)-off;
    called=take((short)h<<3);
}
void g(int value)
{
    integer_out=((short)value<<2)+387<<3;
    call_out=(unsigned short)get_integer();
    guarded=(short)value>>2;
}
struct Data { unsigned short length; int raw; };
extern struct Data data;
extern volatile struct Data voldata;
extern char text[2];
struct Help { int lines; };
extern struct Help help;
extern short geometry;
void fields(unsigned short j)
{
    data.length=(short)data.raw+62;
    text[0]=(char)j;
    voldata.length=(short)voldata.raw+62;
    geometry=(unsigned short)help.lines*11+83;
}
