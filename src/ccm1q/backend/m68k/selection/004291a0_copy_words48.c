/* 004291a0. Copy the twelve words of an expression node in forward order. */
#include "ccm1q_storage.h"
/* Exact external COFF name; this annotation changes binding, not instructions. */
void __cdecl copy_words48(ccm1q_u32 *destination, const ccm1q_u32 *source)
    __asm__("FUN_004291a0");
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
