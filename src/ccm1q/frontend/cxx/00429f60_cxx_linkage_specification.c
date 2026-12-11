/* 00429f60. Decode the language name through the normal literal reader. */
#include "ccm1q_raw.h"
extern void begin_char_constant(void) __asm__("FUN_0041aaad");
extern int __cdecl next_char_constant_char(_BYTE *at_end) __asm__("FUN_0041ab29");
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
int cxx_linkage_specification(void) __asm__("FUN_00429f60");

int cxx_linkage_specification(void)
{
    enum { LINKAGE_C = 0, LINKAGE_UNKNOWN = 1, LINKAGE_CXX = 2 };
    /* Original spellings and result codes at 004a5408 and 004a5400. */
    static const struct {
        const char *name;
        int code;
    } languages[] = { { "C++", LINKAGE_CXX }, { "C", LINKAGE_C } };
    char language[8];
    unsigned int length = 0;
    _BYTE at_end;

    begin_char_constant();
    for (;;) {
        const int decoded = next_char_constant_char(&at_end);
        if (at_end)
            break;
        /* The original consumes the eighth character and selects C. */
        if (length == sizeof(language) - 1)
            return LINKAGE_C;
        language[length++] = (char)decoded;
    }
    language[length] = '\0';
    for (unsigned int i = 0; i < sizeof(languages) / sizeof(languages[0]); ++i) {
        if (!lib_strcmp(language, languages[i].name))
            return languages[i].code;
    }
    return LINKAGE_UNKNOWN;
}
