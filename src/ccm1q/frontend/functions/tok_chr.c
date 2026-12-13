/* Resume the literal decoder across the token's continuation cells. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern int __cdecl decode_string_char(char **cursor, char *end_flag);
extern char *token_literal_cursor;
extern char string_escape_overflow;
extern const SdsTokenTextFragment *token_literal_next_cell;
extern char __cdecl ccm_template_error(char *message);
extern char str_tok_chr[];
int __cdecl tok_chr(char *end_flag, char *overflow_flag);

int __cdecl tok_chr(char *end_flag, char *overflow_flag)
{
    for (;;)
    {
        int decoded_character = decode_string_char(&token_literal_cursor, end_flag);
        if (string_escape_overflow)
            *overflow_flag = 1;
        if (!*end_flag || token_literal_cursor[-1])
            return decoded_character;

        if (!token_literal_next_cell)
        {
            ccm_template_error(str_tok_chr);
            return decoded_character;
        }
        token_literal_cursor = (char *)token_literal_next_cell->text;
        token_literal_next_cell = token_literal_next_cell->next;
    }
}
