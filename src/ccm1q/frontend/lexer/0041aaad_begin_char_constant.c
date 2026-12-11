/* 0041aaad. Prepare direct or replayed literal text for character decoding. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char *char_constant_cursor __asm__("DAT_004b73cc");
extern SdsTokenReplay *replayed_token_list __asm__("DAT_004b73dc");
extern const SdsTokenTextFragment *char_constant_next_cell __asm__("DAT_004b73d4");
extern SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
extern char char_constant_quote __asm__("DAT_004be892");
extern void reset_flag_004bc1dc(void) __asm__("FUN_00492f55");
void begin_char_constant(void) __asm__("FUN_0041aaad");

void begin_char_constant(void)
{
    if (replayed_token_list)
    {
        char_constant_cursor = replayed_token_list->text;
        char_constant_next_cell = nullptr;
    }
    else
    {
        char_constant_cursor = scanned_token->text;
        char_constant_next_cell = scanned_token->suffix;
    }
    if (*char_constant_cursor == 'L')
        ++char_constant_cursor;
    char_constant_quote = *char_constant_cursor++;
    reset_flag_004bc1dc();
}
