/* Copy the twelve words of an expression node in forward order. */
#include "ccm1q_storage.h"
/* External name for the fixed-width record copy. */
void __cdecl copy_words48(ccm1q_u32 *destination, const ccm1q_u32 *source)
;
void __cdecl copy_words48(ccm1q_u32 *destination, const ccm1q_u32 *source)
{
    unsigned int remaining;
    /* Forward word copy, including source/destination overlap; no restrict. */
    for (remaining = 12; remaining != 0; --remaining) {
        *destination = *source;
        ++source;
        ++destination;
    }
}
