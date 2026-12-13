/* Accept the digit-table values for base eight. */
#include "compiler_abi.h"

extern int hex_digit_value(int character);
int octal_digit_value(int character)
{
    int digit = hex_digit_value(character);
    return digit > 7 ? -1 : digit;
}
