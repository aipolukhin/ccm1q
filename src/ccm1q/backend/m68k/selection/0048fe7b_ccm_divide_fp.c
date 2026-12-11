/* 0048fe7b. Decode the operands, divide their internal representations and encode the result. */
#include "record16.h"
int __cdecl ccm_divide_fp(U32 *,const U32 *,const U32 *) __asm__("FUN_0048fe7b");
int __cdecl ccm_divide_fp(U32 *out,const U32 *a,const U32 *b)
{
 Record16 numerator,denominator,result;
 U32 remainder_hi,remainder_lo; int carry;
 decode(&numerator,a);decode(&denominator,b);
 result.flags=(result.flags&~1u)|((numerator.flags^denominator.flags)&1u);
 result.exponent=(I16)((int)numerator.exponent-(int)denominator.exponent);
 result.flags&=~2u;result.flags&=~12u;
 result.lo=0;result.hi=0;
 remainder_hi=numerator.hi;remainder_lo=numerator.lo;
 carry=shift(&remainder_hi,&remainder_lo,1,0);
 shift(&result.hi,&result.lo,1,carry);
 result.exponent=(I16)(result.exponent+1);
 divide64(&remainder_hi,&remainder_lo,&result.hi,&result.lo,&denominator.hi,&denominator.lo);
 result.exponent=(I16)(result.exponent-1);
 return encode(out,&result);
}
