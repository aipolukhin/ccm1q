#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_tokens.h"

short __cdecl make_token_with_text(SdsScannedTokenText *token, short code, const char *text);

short __cdecl make_token_with_text(SdsScannedTokenText *token, short code, const char *text)
{
    start_token(token, 0);

    char quote = 0;
    if (code == TOKEN_STRING_LITERAL)
        quote = '"';
    else if (code == TOKEN_CHARACTER_LITERAL)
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
