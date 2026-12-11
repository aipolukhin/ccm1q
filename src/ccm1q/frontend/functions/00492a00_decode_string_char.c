/* 00492a00. Decode one literal character, carrying a pending escape between text cells. */
#include "ccm1q_raw.h"

extern char string_escape_overflow __asm__("DAT_004be891");
extern char string_numeric_escape __asm__("DAT_004be890");
extern char string_char_state __asm__("DAT_004bc1dc");
extern unsigned int string_char_value __asm__("DAT_004bc1d8");
extern const char *string_escape_start __asm__("DAT_004be894");
extern char allow_doubled_quote __asm__("DAT_004b5d80");
extern char char_constant_quote __asm__("DAT_004be892");
extern int decode_unicode_escape_mode __asm__("DAT_004b5d84");
extern int __cdecl hex_digit_value(int character) __asm__("FUN_00492e48");
extern int __cdecl octal_digit_value(int character) __asm__("FUN_00492ebd");
int __cdecl decode_string_char(char **cursor, char *end_flag) __asm__("FUN_00492a00");

/* O(n) time for the n consumed bytes and O(1) extra space. */
int __cdecl decode_string_char(char **cursor, char *end_flag)
{
    enum {
        PLAIN_TEXT, AFTER_BACKSLASH, HEX_PREFIX, HEX_DIGITS, ONE_OCTAL_DIGIT, TWO_OCTAL_DIGITS,
    };

    char *read_at = *cursor;
    char ended = 0;
    if (string_char_state == PLAIN_TEXT)
    {
        string_escape_overflow = 0;
        string_numeric_escape = 0;
    }

    for (;;)
    {
        unsigned char byte = (unsigned char)*read_at++;
        if (!byte)
        {
            ended = 1;
            if (string_char_state == PLAIN_TEXT)
                string_char_value = 0;
            break;
        }

        switch (string_char_state)
        {
            case PLAIN_TEXT:
                if (byte == '\\')
                {
                    string_escape_start = read_at - 1;
                    string_char_value = 0;
                    string_char_state = AFTER_BACKSLASH;
                    continue;
                }
                if (byte == char_constant_quote)
                {
                    if (allow_doubled_quote && *read_at == char_constant_quote)
                        ++read_at;
                    else
                        ended = 1;
                }
                string_char_value = byte;
                goto decoded;

            case AFTER_BACKSLASH:
                switch (byte)
                {
                    case 'a': byte = '\a'; break;
                    case 'b': byte = '\b'; break;
                    case 'f': byte = '\f'; break;
                    case 'n': byte = '\n'; break;
                    case 'r': byte = '\r'; break;
                    case 't': byte = '\t'; break;
                    case 'v': byte = '\v'; break;
                    case 'x':
                        string_char_value = 'x';
                        string_char_state = HEX_PREFIX;
                        continue;
                    default:
                        if (byte == 'u' && decode_unicode_escape_mode)
                        {
                            for (int digit_index = 0; digit_index < 4; ++digit_index)
                            {
                                int digit = hex_digit_value((signed char)*read_at++);
                                if (digit < 0)
                                {
                                    string_char_value = 0x10000;
                                    --read_at;
                                    ended = 1;
                                    goto decoded;
                                }
                                string_char_value = string_char_value * 16u + (unsigned int)digit;
                            }
                            string_char_state = PLAIN_TEXT;
                            goto decoded;
                        }

                        int octal_digit = octal_digit_value(byte);
                        if (octal_digit >= 0)
                        {
                            string_char_value = (unsigned int)octal_digit;
                            string_char_state = ONE_OCTAL_DIGIT;
                            string_numeric_escape = 1;
                            continue;
                        }
                        break;
                }
                string_char_value = byte;
                string_char_state = PLAIN_TEXT;
                goto decoded;

            case HEX_PREFIX:
            case HEX_DIGITS:
            {
                int digit = hex_digit_value(byte);
                if (digit < 0)
                {
                    --read_at;
                    string_char_state = PLAIN_TEXT;
                    goto decoded;
                }
                if (string_char_state == HEX_PREFIX)
                    string_char_value = 0;
                if (string_char_value > 0x0fffffffu)
                    string_escape_overflow = 1;
                /* The compiler accumulates modulo 2^32 even after flagging overflow. */
                string_char_value = string_char_value * 16u + (unsigned int)digit;
                string_char_state = HEX_DIGITS;
                string_numeric_escape = 1;
                continue;
            }

            case ONE_OCTAL_DIGIT:
            case TWO_OCTAL_DIGITS:
            {
                int digit = octal_digit_value(byte);
                if (digit < 0)
                {
                    --read_at;
                    string_char_state = PLAIN_TEXT;
                    goto decoded;
                }
                string_char_value = string_char_value * 8u + (unsigned int)digit;
                if (string_char_state == TWO_OCTAL_DIGITS)
                {
                    string_char_state = PLAIN_TEXT;
                    goto decoded;
                }
                string_char_state = TWO_OCTAL_DIGITS;
                continue;
            }

            default:
                goto decoded;
        }
    }

decoded:
    if (string_char_state == PLAIN_TEXT)
        string_escape_start = nullptr;
    *end_flag = ended;
    *cursor = read_at;
    return (int)string_char_value;
}
