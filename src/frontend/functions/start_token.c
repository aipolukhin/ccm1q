/* Initialise the scanner's inline token text and continuation state. */
#include "compiler_abi.h"
#include "scanner_text.h"

extern int newline_seen;
extern SdsTokenTextFragment *last_token_text_cell;
extern int using_token_spill_buffer;
SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line);

SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line)
{
    token->position = line;
    token->starts_line = newline_seen != 0;
    token->text_length = 0;
    token->suffix = 0;
    token_text_cursor = token->text;
    current_token = token;
    last_token_text_cell = 0;
    using_token_spill_buffer = 0;
    token_text_room = 40;
    return token;
}
