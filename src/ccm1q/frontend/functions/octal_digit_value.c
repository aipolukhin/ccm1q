/* Accept the digit-table values for base eight. */
#include "compiler_abi.h"

extern int __cdecl hex_digit_value(int character);
int __cdecl octal_digit_value(int character);

int __cdecl octal_digit_value(int character)
{
    int digit = hex_digit_value(character);
    return digit > 7 ? -1 : digit;
}
