/* Start a literal token at its text and continuation chain. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern void reset_string_char_state(void);
extern char *token_literal_cursor;
extern const SdsTokenTextFragment *token_literal_next_cell;
extern char char_constant_quote;
char __cdecl tok_begin(char *cursor, const SdsTokenTextFragment *next_cell, char quote);

char __cdecl tok_begin(char *cursor, const SdsTokenTextFragment *next_cell, char quote)
{
    reset_string_char_state();
    token_literal_cursor = cursor;
    token_literal_next_cell = next_cell;
    char_constant_quote = quote;
    return quote;
}
