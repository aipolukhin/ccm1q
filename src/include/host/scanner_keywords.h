#ifndef CCM1Q_SCANNER_KEYWORDS_H
#define CCM1Q_SCANNER_KEYWORDS_H

#include "scanner_tokens.h"

enum KeywordDialect {
    KEYWORD_STANDARD_C = 1,
    KEYWORD_C_EXTENSION = 2,
    KEYWORD_CXX = 4
};

typedef struct ScannerKeyword {
    const char *spelling;
    unsigned short token;
    unsigned short dialects;
    struct ScannerKeyword *next;
} ScannerKeyword;

enum { KEYWORD_BUCKET_COUNT = 16 };

_Static_assert(sizeof(ScannerKeyword) == 12 &&
               __builtin_offsetof(ScannerKeyword, token) == 4 &&
               __builtin_offsetof(ScannerKeyword, dialects) == 6 &&
               __builtin_offsetof(ScannerKeyword, next) == 8,
               "scanner keyword entry layout");

extern ScannerKeyword keyword_table[];
extern ScannerKeyword *keyword_buckets[KEYWORD_BUCKET_COUNT];

int __cdecl string_hash16(const char *text);
ScannerKeyword *__cdecl build_keyword_buckets(int strict_c_syntax);
short __cdecl find_hashed_name(const char *spelling);

#endif
