/* 00492ebd. Accept the digit-table values for base eight. */
#include "ccm1q_raw.h"

extern int __cdecl hex_digit_value(int character) __asm__("FUN_00492e48");
int __cdecl octal_digit_value(int character) __asm__("FUN_00492ebd");

int __cdecl octal_digit_value(int character)
{
    int digit = hex_digit_value(character);
    return digit > 7 ? -1 : digit;
}
