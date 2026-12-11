/* 0046b3ab. Initialise the scanner's inline token text and continuation state. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern int newline_seen __asm__("DAT_004acae0");
extern char *token_text_end __asm__("DAT_004bd12c");
extern SdsScannedTokenText *current_token __asm__("DAT_004bd134");
extern SdsTokenTextFragment *last_token_text_cell __asm__("DAT_004bd138");
extern int using_token_spill_buffer __asm__("DAT_004bd240");
extern int token_text_room __asm__("DAT_004bd130");
SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line) __asm__("FUN_0046b3ab");

SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line)
{
    token->position = line;
    token->starts_line = newline_seen != 0;
    token->text_length = 0;
    token->suffix = nullptr;
    token_text_end = token->text;
    current_token = token;
    last_token_text_cell = nullptr;
    using_token_spill_buffer = 0;
    token_text_room = 40;
    return token;
}
