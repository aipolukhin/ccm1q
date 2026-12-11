/* 0047b5b9. Hash the configured prefix of an identifier to one of 251 buckets. */
#include "ccm1q_raw.h"

extern unsigned short symbol_length_limit __asm__("DAT_004a2764");
int __cdecl identifier_hash(const char *identifier) __asm__("FUN_0047b5b9");

/* O(n) time over the inspected prefix and O(1) additional space. */
int __cdecl identifier_hash(const char *identifier)
{
    unsigned short prefix_limit = symbol_length_limit;
    unsigned short length = 0;
    unsigned short hash = 0;
    for (; *identifier && ++length <= prefix_limit; ++identifier)
        hash = 8 * hash + (signed char)*identifier;
    return hash % 251;
}
