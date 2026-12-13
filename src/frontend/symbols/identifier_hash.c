/* Hash the configured prefix of an identifier to one of 251 buckets. */
#include "compiler_abi.h"

extern unsigned short symbol_length_limit;
int __cdecl identifier_hash(const char *identifier);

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
