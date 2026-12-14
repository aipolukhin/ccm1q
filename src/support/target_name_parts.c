#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "ascii_text.h"

extern char *target_parts[8];
extern char m32r_parts_prefix[];
extern char str_trgt_strv[];
char *target_name_text(unsigned short magic);
char *lib_strchr(const char *text, int character);
char **target_name_parts(unsigned short magic)
{
    char *part = target_name_text(magic);
    int m32r = compare_folded_n(part, m32r_parts_prefix, 4) == 0;
    unsigned int count = 0;
    const unsigned int limit = sizeof(target_parts) / sizeof(*target_parts) - 1;

    while (count < limit && part && *part) {
        target_parts[count++] = part;
        char *slash = lib_strchr(part, '/');
        if (m32r) {
            while (slash) {
                *slash = '_';
                slash = lib_strchr(slash + 1, '/');
            }
            break;
        }
        part = slash;
        if (part)
            *part++ = '\0';
    }

    if (count == limit) {
        report_internal_error(str_trgt_strv);
    }
    target_parts[count] = NULL;
    return target_parts;
}
