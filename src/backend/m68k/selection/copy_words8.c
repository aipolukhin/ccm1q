/* Copy both words of a type header and return the second word. */
#include "ccm1q_storage.h"
ccm1q_u32 __cdecl copy_words8(ccm1q_u32 *destination, const ccm1q_u32 *source)
;
ccm1q_u32 __cdecl copy_words8(ccm1q_u32 *destination, const ccm1q_u32 *source)
{
    ccm1q_u32 first;
    ccm1q_u32 second;
    /* Load both words first so overlapping operands work. */
    first = source[0];
    second = source[1];
    destination[0] = first;
    destination[1] = second;
    /* The return value also supplies the second word to the caller. */
    return second;
}
