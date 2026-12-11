/* 0048fbc8. Compare encoded floating values and return 2 for an unordered comparison. */
#include "record16.h"
int __cdecl ccm_compare_fp(const U32 *,const U32 *) __asm__("FUN_0048fbc8");
int __cdecl ccm_compare_fp(const U32 *a,const U32 *b)
{
 Record16 left,right; int direction,left_nonzero,right_nonzero;
 decode(&left,a);decode(&right,b);
 if(((left.flags>>2)&3u)||((right.flags>>2)&3u)) return 2;
 if(((left.flags&1u)^right.flags)&1u) {
  if(left.hi||left.lo||right.hi||right.lo) return (int)(right.flags&1u)-(int)(left.flags&1u);
  return 0;
 }
 direction=(left.flags&1u)?-1:1;
 if((left.flags&2u)&&(right.flags&2u)) return 0;
 if(left.flags&2u) return direction;
 if(right.flags&2u) return -direction;
 left_nonzero=(left.hi||left.lo)?1:0;right_nonzero=(right.hi||right.lo)?1:0;
 if(right_nonzero<left_nonzero) return direction;
 if(right_nonzero>left_nonzero) return -direction;
 if(!left_nonzero) return 0;
 if(right.exponent<left.exponent) return direction;
 if(right.exponent>left.exponent) return -direction;
 if(right.hi<left.hi) return direction;
 if(right.hi>left.hi) return -direction;
 if(right.lo<left.lo) return direction;
 if(right.lo>left.lo) return -direction;
 return 0;
}
