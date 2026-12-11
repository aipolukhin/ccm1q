/* 00492e48. Convert a character through the compiler's ASCII digit table. */
#include "ccm1q_raw.h"

extern char hex_digits[] __asm__("s_0123456789abcdef_004b5d88");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern int __cdecl ascii_lower(int character) __asm__("FUN_004925d0");
int __cdecl hex_digit_value(int character) __asm__("FUN_00492e48");

int __cdecl hex_digit_value(int character)
{
    if (!character)
        return -1;
    const char *digit = lib_strchr(hex_digits, ascii_lower(character));
    return digit ? (int)(digit - hex_digits) : -1;
}
