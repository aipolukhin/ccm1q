/* Convert a character through the compiler's ASCII digit table. */
#include "compiler_abi.h"

extern char lowercase_hex_digits[];
char *lib_strchr(const char *text, int character);
int ascii_lower(int character);
int hex_digit_value(int character)
{
    if (!character)
        return -1;
    const char *digit = lib_strchr(lowercase_hex_digits, ascii_lower(character));
    return digit ? (int)(digit - lowercase_hex_digits) : -1;
}
