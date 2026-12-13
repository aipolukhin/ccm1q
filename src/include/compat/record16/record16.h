/* The floating-point record occupies 16 bytes, with a volatile flags word. */


typedef unsigned int U32;
typedef short I16;
typedef struct Record16 { U32 hi,lo; I16 exponent; unsigned short reserved; volatile U32 flags; } Record16;
typedef char size16[sizeof(Record16)==16?1:-1];
typedef char offset8[__builtin_offsetof(Record16,exponent)==8?1:-1];
typedef char offset12[__builtin_offsetof(Record16,flags)==12?1:-1];
int decode(Record16 *,const U32 *);
int encode(U32 *,Record16 *);
int shift(U32 *,U32 *,int,int);
int add64(U32 *,U32 *,U32 *,U32 *);
int nonzero(const U32 *);
void divide64(U32 *,U32 *,U32 *,U32 *,U32 *,U32 *);
static void copy_record(Record16 *to,const Record16 *from) {
 unsigned int i; unsigned char *d=(unsigned char *)to; const unsigned char *s=(const unsigned char *)from;
 for(i=0;i<16;++i) d[i]=s[i];
}
