#include "scanner_keywords.h"

int __cdecl string_hash16(const char *text)
{
    unsigned int byte_sum = 0;

    while (*text)
        byte_sum += (unsigned char)*text++;
    return byte_sum & (KEYWORD_BUCKET_COUNT - 1);
}
