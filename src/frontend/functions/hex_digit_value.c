/* Convert a character through the compiler's ASCII digit table. */
#include "compiler_abi.h"

extern char hex_digits[];
extern char *lib_strchr(const char *text, int character);
extern int ascii_lower(int character);
int hex_digit_value(int character)
{
    if (!character)
        return -1;
    const char *digit = lib_strchr(hex_digits, ascii_lower(character));
    return digit ? (int)(digit - hex_digits) : -1;
}
