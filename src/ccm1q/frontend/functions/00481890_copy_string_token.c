/* 00481890. Decode a quoted token into a terminated caller buffer. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char __cdecl tok_begin(char *cursor, const SdsTokenTextFragment *next_cell, char quote) __asm__("FUN_00481935");
extern int __cdecl tok_chr(char *end_flag, char *overflow_flag) __asm__("FUN_0048195d");
int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");

int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity)
{
    char end_flag = 0;
    char overflow_flag;
    int remaining = capacity - 1;
    tok_begin(token->text + 1, token->suffix, '"');

    for (;;)
    {
        int decoded_character = tok_chr(&end_flag, &overflow_flag);
        if (end_flag)
        {
            *output = '\0';
            return 1;
        }
        if (!decoded_character)
            continue;
        if (!remaining--)
            break;
        *output++ = (char)decoded_character;
    }
    *output = '\0';
    return 0;
}
