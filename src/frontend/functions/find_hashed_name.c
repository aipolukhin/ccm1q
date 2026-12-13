#include "scanner_keywords.h"

extern int __cdecl lib_strcmp(const char *first, const char *second);

short __cdecl find_hashed_name(const char *spelling)
{
    const ScannerKeyword *keyword;

    for (keyword = keyword_buckets[string_hash16(spelling)]; keyword; keyword = keyword->next) {
        if (!lib_strcmp(keyword->spelling, spelling))
            return keyword->token;
    }
    return TOKEN_NONE;
}
