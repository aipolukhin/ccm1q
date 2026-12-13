/* Convert a character through the compiler's ASCII digit table. */
#include "compiler_abi.h"

extern char hex_digits[];
extern char *__cdecl lib_strchr(const char *text, int character);
extern int __cdecl ascii_lower(int character);
int __cdecl hex_digit_value(int character);

int __cdecl hex_digit_value(int character)
{
    if (!character)
        return -1;
    const char *digit = lib_strchr(hex_digits, ascii_lower(character));
    return digit ? (int)(digit - hex_digits) : -1;
}
