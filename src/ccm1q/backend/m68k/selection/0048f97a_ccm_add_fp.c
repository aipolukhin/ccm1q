/* 0048f97a. Add two encoded floating values. A zero input returns the other operand's words
 * directly. */
#include "record16.h"
int __cdecl ccm_add_fp(U32 *,const U32 *,const U32 *) __asm__("FUN_0048f97a");
int __cdecl ccm_add_fp(U32 *out,const U32 *a,const U32 *b)
{
 Record16 left,right,scratch;
 U32 result;
 if(!nonzero(a)) { result=b[1]; out[0]=b[0]; out[1]=result; return (int)result; }
 if(!nonzero(b)) { result=a[1]; out[0]=a[0]; out[1]=result; return (int)result; }
 decode(&left,a); decode(&right,b);
 if(right.exponent<left.exponent) {
  copy_record(&scratch,&left);copy_record(&left,&right);copy_record(&right,&scratch);
 }
 shift(&left.hi,&left.lo,(int)right.exponent-(int)left.exponent,0);
 left.exponent=right.exponent;
 if(((left.flags&1u)^right.flags)&1u) {
  if(right.hi<left.hi||(right.hi==left.hi&&right.lo<=left.lo)) {
   if(right.lo>left.lo) { left.lo-=right.lo;left.hi-=right.hi+1u; }
   else { left.lo-=right.lo;left.hi-=right.hi; }
  } else {
   if(right.lo<left.lo) { left.lo=right.lo-left.lo;left.hi=right.hi-(left.hi+1u); }
   else { left.lo=right.lo-left.lo;left.hi=right.hi-left.hi; }
   left.flags=(left.flags&~1u)|(right.flags&1u);
  }
 } else if(add64(&left.hi,&left.lo,&right.hi,&right.lo)) {
  shift(&left.hi,&left.lo,1,1);left.exponent=(I16)(left.exponent+1);
 }
 return encode(out,&left);
}
