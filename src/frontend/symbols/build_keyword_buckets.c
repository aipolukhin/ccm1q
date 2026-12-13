#include "options_file.h"
#include "scanner_keywords.h"

ScannerKeyword *__cdecl build_keyword_buckets(int strict_c_syntax)
{
    ScannerKeyword *keyword;
    int bucket;

    for (bucket = 0; bucket < KEYWORD_BUCKET_COUNT; ++bucket)
        keyword_buckets[bucket] = 0;

    for (keyword = keyword_table; keyword->spelling; ++keyword) {
        unsigned short dialects = keyword->dialects;
        if ((dialects & KEYWORD_STANDARD_C) ||
            ((dialects & KEYWORD_C_EXTENSION) && !strict_c_syntax) ||
            ((dialects & KEYWORD_CXX) && compiler_options.dialect)) {
            bucket = string_hash16(keyword->spelling);
            keyword->next = keyword_buckets[bucket];
            keyword_buckets[bucket] = keyword;
        }
    }
    return keyword;
}
