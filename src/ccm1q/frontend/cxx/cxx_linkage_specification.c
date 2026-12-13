/* Decode the language name through the normal literal reader. */
#include "compiler_abi.h"
extern void begin_char_constant(void);
extern int __cdecl next_char_constant_char(unsigned char *at_end);
extern int __cdecl lib_strcmp(const char *, const char *);
int cxx_linkage_specification(void);

int cxx_linkage_specification(void)
{
    enum { LINKAGE_C = 0, LINKAGE_UNKNOWN = 1, LINKAGE_CXX = 2 };
    /* Original spellings and result codes at link_addresses_9 and byte_table_9. */
    static const struct {
        const char *name;
        int code;
    } languages[] = { { "C++", LINKAGE_CXX }, { "C", LINKAGE_C } };
    char language[8];
    unsigned int length = 0;
    unsigned char at_end;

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
