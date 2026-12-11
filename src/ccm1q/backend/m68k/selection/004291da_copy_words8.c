/* 004291da. Copy both words of a type header and return the second word. */
#include "ccm1q_storage.h"
ccm1q_u32 __cdecl copy_words8(ccm1q_u32 *destination, const ccm1q_u32 *source)
    __asm__("FUN_004291da");
ccm1q_u32 __cdecl copy_words8(ccm1q_u32 *destination, const ccm1q_u32 *source)
{
    ccm1q_u32 first;
    ccm1q_u32 second;
    /* Both reads precede either write, as in the original four MOVs. */
    first = source[0];
    second = source[1];
    destination[0] = first;
    destination[1] = second;
    /* Original physical RET preserves EAX containing the second source word. */
    return second;
}
