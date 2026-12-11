/* 00481935. Start a literal token at its text and continuation chain. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern void reset_flag_004bc1dc(void) __asm__("FUN_00492f55");
extern char *token_literal_cursor __asm__("DAT_004b9d54");
extern const SdsTokenTextFragment *token_literal_next_cell __asm__("DAT_004b9d50");
extern char char_constant_quote __asm__("DAT_004be892");
char __cdecl tok_begin(char *cursor, const SdsTokenTextFragment *next_cell, char quote) __asm__("FUN_00481935");

char __cdecl tok_begin(char *cursor, const SdsTokenTextFragment *next_cell, char quote)
{
    reset_flag_004bc1dc();
    token_literal_cursor = cursor;
    token_literal_next_cell = next_cell;
    char_constant_quote = quote;
    return quote;
}
