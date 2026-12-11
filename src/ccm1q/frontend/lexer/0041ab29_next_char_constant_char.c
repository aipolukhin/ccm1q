/* 0041ab29. Read the next literal character through continuation cells and adjacent strings. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern int __cdecl decode_string_char(char **cursor, char *end_flag) __asm__("FUN_00492a00");
extern char *char_constant_cursor __asm__("DAT_004b73cc");
extern char char_constant_quote __asm__("DAT_004be892");
extern int unget_token(void) __asm__("FUN_0041a869");
extern int next_token(void) __asm__("FUN_0041a750");
extern SdsTokenReplay *replayed_token_list __asm__("DAT_004b73dc");
extern const SdsTokenTextFragment *char_constant_next_cell __asm__("DAT_004b73d4");
extern SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
int __cdecl next_char_constant_char(_BYTE *at_end) __asm__("FUN_0041ab29");

int __cdecl next_char_constant_char(_BYTE *at_end)
{
    enum { STRING_TOKEN = 58 };
    for (;;)
    {
        int decoded_character = decode_string_char(&char_constant_cursor, (char *)at_end);
        if (!*at_end)
            return decoded_character;

        if (char_constant_cursor[-1])
        {
            if (char_constant_quote != '"')
                return decoded_character;
            if (next_token() != STRING_TOKEN)
            {
                unget_token();
                return decoded_character;
            }
            if (replayed_token_list)
            {
                char_constant_cursor = replayed_token_list->text + 1;
                char_constant_next_cell = nullptr;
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
