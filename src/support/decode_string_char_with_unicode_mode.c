/* Set the Unicode-escape mode for this decode and clear it
 * afterward, as the original does. */
#include "compiler_abi.h"
extern int decode_unicode_escape_mode;
extern int decode_string_char_from_start(char **, char *);
int decode_string_char_with_unicode_mode(char **cursor, char *end_flag, int unicode_mode);

int decode_string_char_with_unicode_mode(char **cursor, char *end_flag, int unicode_mode)
{
    decode_unicode_escape_mode = unicode_mode;
    int character = decode_string_char_from_start(cursor, end_flag);
    decode_unicode_escape_mode = 0;
    return character;
}
