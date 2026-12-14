/* Read the next literal character through continuation cells and adjacent strings. */
#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_token_source.h"
#include "cxx_parse_state.h"

int decode_string_char(char **cursor, char *end_flag);
extern char *char_constant_cursor;
extern char char_constant_quote;
int unget_token(void);
int next_token(void);
extern SdsTokenReplay *replayed_token_list;
extern const SdsTokenTextFragment *char_constant_next_cell;
int next_char_constant_char(unsigned char *at_end)
{
    for (;;)
    {
        int decoded_character = decode_string_char(&char_constant_cursor, (char *)at_end);
        if (!*at_end)
            return decoded_character;

        if (char_constant_cursor[-1])
        {
            if (char_constant_quote != '"')
                return decoded_character;
            if (next_token() != TOKEN_STRING_LITERAL)
            {
                unget_token();
                return decoded_character;
            }
            if (replayed_token_list)
            {
                char_constant_cursor = replayed_token_list->text + 1;
                char_constant_next_cell = 0;
            }
            else
            {
                char_constant_cursor = scanned_token->text + 1;
                char_constant_next_cell = scanned_token->suffix;
            }
        }
        else
        {
            if (!char_constant_next_cell)
                return char_constant_quote;
            char_constant_cursor = (char *)char_constant_next_cell->text;
            char_constant_next_cell = char_constant_next_cell->next;
        }
    }
}
