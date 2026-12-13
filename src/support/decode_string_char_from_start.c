/* Clear any pending escape before decoding a character. */
#include "compiler_abi.h"
extern char string_char_state;
extern int decode_string_char(char **, char *);
int decode_string_char_from_start(char **cursor, char *end_flag);

int decode_string_char_from_start(char **cursor, char *end_flag)
{
    string_char_state = 0;
    return decode_string_char(cursor, end_flag);
}
