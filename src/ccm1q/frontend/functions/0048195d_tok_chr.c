/* 0048195d. Resume the literal decoder across the token's continuation cells. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern int __cdecl decode_string_char(char **cursor, char *end_flag) __asm__("FUN_00492a00");
extern char *token_literal_cursor __asm__("DAT_004b9d54");
extern char string_escape_overflow __asm__("DAT_004be891");
extern const SdsTokenTextFragment *token_literal_next_cell __asm__("DAT_004b9d50");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_tok_chr[] __asm__("s_tok_chr_004b4754");
int __cdecl tok_chr(char *end_flag, char *overflow_flag) __asm__("FUN_0048195d");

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
