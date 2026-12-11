/* 00481bfd creates a token from ordinary text and uses the scanner's
 * continuation cells when the inline text buffer fills. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char *token_text_end __asm__("DAT_004bd12c");
extern SdsScannedTokenText *current_token __asm__("DAT_004bd134");
extern int token_text_room __asm__("DAT_004bd130");
extern SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line) __asm__("FUN_0046b3ab");
extern char __cdecl spill_token_text(char byte) __asm__("FUN_0046b427");
extern char *__cdecl finish_token_text(__int16 code) __asm__("FUN_0046b4e3");
__int16 __cdecl make_token_with_text(SdsScannedTokenText *token, __int16 code, const char *text) __asm__("FUN_00481bfd");

static void append_token_text_byte(char byte);

__int16 __cdecl make_token_with_text(SdsScannedTokenText *token, __int16 code, const char *text)
{
    enum { TOKEN_STRING = 58, TOKEN_CHARACTER = 59 };
    start_token(token, 0);

    char quote = 0;
    if (code == TOKEN_STRING)
        quote = '"';
    else if (code == TOKEN_CHARACTER)
        quote = '\'';
    if (quote)
        append_token_text_byte(quote);

    for (const char *cursor = text; *cursor; ++cursor) {
        char byte = *cursor;
        if (quote && (byte == '\\' || byte == '"' || byte == '\''))
            append_token_text_byte('\\');
        append_token_text_byte(byte);
    }

    if (quote)
        append_token_text_byte(quote);
    finish_token_text(code);
    return code;
}

static void append_token_text_byte(char byte)
{
    ++current_token->text_length;
    if (--token_text_room)
        *token_text_end++ = byte;
    else
        spill_token_text(byte);
}
