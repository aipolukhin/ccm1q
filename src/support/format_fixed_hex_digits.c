#include "hex_format.h"

extern char hex_format_buffer[17];

char *format_fixed_hex_digits(unsigned int value, unsigned int digit_count)
{
    char *digit = hex_format_buffer + sizeof(hex_format_buffer) - 1;

    if (digit_count >= sizeof(hex_format_buffer))
        digit_count = sizeof(hex_format_buffer) - 1;
    *digit = '\0';
    while (digit_count-- != 0) {
        *--digit = (char)hex_digit(value);
        value >>= 4;
    }
    return digit;
}
