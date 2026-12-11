/* Hex-Rays raw control flow retained; physical local-storage repair.
   Binary 494d60 writes sixteen bytes; 4945a0 reads the same record.
   Volatile flags preserve the observed RMW of unspecified upper bits.
   No added initialization and no floating host arithmetic. */
typedef unsigned int U32;
typedef short I16;
typedef struct Record16 { U32 hi,lo; I16 exponent; unsigned short reserved; volatile U32 flags; } Record16;
typedef char size16[sizeof(Record16)==16?1:-1];
typedef char offset8[__builtin_offsetof(Record16,exponent)==8?1:-1];
typedef char offset12[__builtin_offsetof(Record16,flags)==12?1:-1];
extern int __cdecl decode(Record16 *,const U32 *) __asm__("ccm_46554e5f3030343934643630");
extern int __cdecl encode(U32 *,Record16 *) __asm__("ccm_46554e5f3030343934356130");
extern int __cdecl shift(U32 *,U32 *,int,int) __asm__("ccm_46554e5f3030343934393530");
extern int __cdecl add64(U32 *,U32 *,U32 *,U32 *) __asm__("ccm_46554e5f3030343934616131");
extern int __cdecl nonzero(const U32 *) __asm__("ccm_46554e5f3030343866383530");
extern void __cdecl divide64(U32 *,U32 *,U32 *,U32 *,U32 *,U32 *) __asm__("ccm_46554e5f3030343934633831");
static void copy_record(Record16 *to,const Record16 *from) {
 unsigned int i; unsigned char *d=(unsigned char *)to; const unsigned char *s=(const unsigned char *)from;
 for(i=0;i<16;++i) d[i]=s[i];
}
