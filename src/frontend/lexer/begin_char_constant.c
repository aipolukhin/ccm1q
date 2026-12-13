/* Prepare direct or replayed literal text for character decoding. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern char *char_constant_cursor;
extern SdsTokenReplay *replayed_token_list;
extern const SdsTokenTextFragment *char_constant_next_cell;
extern SdsScannedTokenText *scanned_token;
extern char char_constant_quote;
extern void reset_string_char_state(void);
void begin_char_constant(void);

void begin_char_constant(void)
{
    if (replayed_token_list)
    {
        char_constant_cursor = replayed_token_list->text;
        char_constant_next_cell = 0;
    }
    else
    {
        char_constant_cursor = scanned_token->text;
        char_constant_next_cell = scanned_token->suffix;
    }
    if (*char_constant_cursor == 'L')
        ++char_constant_cursor;
    char_constant_quote = *char_constant_cursor++;
    reset_string_char_state();
}
