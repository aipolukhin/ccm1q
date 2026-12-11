/* 00492318 returns a vector into the shared target-name buffer.
 * In an m32r name, a slash is part of the processor spelling. */
#include "ccm1q_raw.h"

extern char *target_parts[8] __asm__("DAT_004bc168");
extern char m32r_parts_prefix[] __asm__("DAT_004b5d38");
extern char str_trgt_strv[] __asm__("s_trgt_strv_004b5d40");
extern char *__cdecl target_name_text(unsigned __int16 magic) __asm__("FUN_0049216e");
extern int __cdecl compare_folded_n(_BYTE *left, char *right, int count) __asm__("FUN_004926b4");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
char **__cdecl target_name_parts(unsigned __int16 magic) __asm__("FUN_00492318");

char **__cdecl target_name_parts(unsigned __int16 magic)
{
    char *part = target_name_text(magic);
    int m32r = compare_folded_n((_BYTE *)part, m32r_parts_prefix, 4) == 0;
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
        /* Diagnostic 0x229 terminates via ccm_template_error. */
        ccm_template_error(str_trgt_strv);
        return NULL;
    }
    target_parts[count] = NULL;
    return target_parts;
}
