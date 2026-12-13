#include "compiler_abi.h"

extern char hex_format_buffer[17];
extern int __cdecl hex_digit(char number);
char *__cdecl format_fixed_hex_digits(unsigned int value, unsigned int digit_count);

char *__cdecl format_fixed_hex_digits(unsigned int value, unsigned int digit_count)
{
    char *digit = hex_format_buffer + sizeof(hex_format_buffer) - 1;
    *digit = '\0';
    while (digit_count-- != 0) {
        *--digit = (char)hex_digit((char)value);
        value >>= 4;
    }
    return digit;
}
