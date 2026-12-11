/* 00492f1a. Set the Unicode-escape mode for this decode and clear it
 * afterward, as the original does. */
#include "ccm1q_raw.h"
extern int decode_unicode_escape_mode __asm__("DAT_004b5d84");
extern int decode_string_char_from_start(char **, char *) __asm__("FUN_00492ef3");
int decode_string_char_with_unicode_mode(char **cursor, char *end_flag, int unicode_mode) __asm__("FUN_00492f1a");

int decode_string_char_with_unicode_mode(char **cursor, char *end_flag, int unicode_mode)
{
    decode_unicode_escape_mode = unicode_mode;
    int character = decode_string_char_from_start(cursor, end_flag);
    decode_unicode_escape_mode = 0;
    return character;
}
