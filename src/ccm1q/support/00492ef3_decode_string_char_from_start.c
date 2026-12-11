/* 00492ef3. Clear any pending escape before decoding a character. */
#include "ccm1q_raw.h"
extern char string_char_state __asm__("DAT_004bc1dc");
extern int decode_string_char(char **, char *) __asm__("FUN_00492a00");
int decode_string_char_from_start(char **cursor, char *end_flag) __asm__("FUN_00492ef3");

int decode_string_char_from_start(char **cursor, char *end_flag)
{
    string_char_state = 0;
    return decode_string_char(cursor, end_flag);
}
