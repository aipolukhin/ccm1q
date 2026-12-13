/* Copies a quoted token with its starting source line and optional wide prefix. Preserves escaped characters and the native newline and empty-character diagnostics. */
#include "compiler_abi.h"
#include "scanner_token_source.h"

extern void __cdecl out_align(int alignment);
extern void __cdecl out_char(int character);
extern int source_getc(void);
extern int __cdecl src_push(int character);
extern char __cdecl ccm_raw_template_message(char *message);
extern unsigned char suppress_quoted_newline_diagnostic;
extern char str_illegal_newline_in_character_or_s[];
extern char str_empty_character_literal_2[];
char __cdecl copy_quoted_literal(const ccm1q_scanner_token_view *token, int delimiter, int wide_literal);

char __cdecl copy_quoted_literal(
    const ccm1q_scanner_token_view *token, int delimiter, int wide_literal)
{
    out_align(scanner_token_source_line(token));
    if (wide_literal)
        out_char('L');
    out_char(delimiter);

    int has_content = 0;
    for (;;) {
        int character = source_getc();
        while (character == '\\') {
            character = source_getc();
            if (character == '\n')
                break;
            out_char('\\');
            out_char(character);
            has_content = 1;
            character = source_getc();
        }
        out_char(character);
        if (character == '\n') {
            if (!suppress_quoted_newline_diagnostic)
                ccm_raw_template_message(str_illegal_newline_in_character_or_s);
            src_push('\n');
            character = delimiter;
        }
        if (character == delimiter)
            return delimiter == '\'' && !has_content ? ccm_raw_template_message(str_empty_character_literal_2) : (char)character;
        has_content = 1;
    }
}
