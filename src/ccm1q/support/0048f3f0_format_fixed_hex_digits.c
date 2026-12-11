/* 0048f3f0 writes a fixed width into the 16 digits before the shared
 * terminator. Shifting the 32-bit value pads additional digits with zeros. */
#include "ccm1q_raw.h"

extern char hex_format_buffer[17] __asm__("DAT_004b54b0");
extern int __cdecl hex_digit(char number) __asm__("FUN_00494580");
char *__cdecl format_fixed_hex_digits(unsigned int value, unsigned int digit_count) __asm__("FUN_0048f3f0");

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
