/* 0046b58a copy_quoted_literal (READ: IDA. Copies a quoted token with its starting source line and optional wide prefix. Preserves escaped characters and the native newline and empty-character diagnostics.) */
#include "ccm1q_raw.h"
#include "scanner_token_source.h"

extern void __cdecl out_align(int alignment) __asm__("FUN_00419cb0");
extern void __cdecl out_char(int character) __asm__("FUN_00419ce0");
extern int source_getc(void) __asm__("FUN_004197dc");
extern int __cdecl src_push(int character) __asm__("FUN_00419975");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern unsigned char ccm1q_ref_004a26a4 __asm__("DAT_004a26a4");
extern char str_illegal_newline_in_character_or_s[] __asm__("s_illegal_newline_in_character_or_s_004a0080");
extern char str_empty_character_literal_004acafc[] __asm__("s_empty_character_literal_004acafc");
char __cdecl copy_quoted_literal(const ccm1q_scanner_token_view *token, int delimiter, int wide_literal) __asm__("FUN_0046b58a");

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
            if (!ccm1q_ref_004a26a4)
                ccm_raw_template_message(str_illegal_newline_in_character_or_s);
            src_push('\n');
            character = delimiter;
        }
        if (character == delimiter)
            return delimiter == '\'' && !has_content ? ccm_raw_template_message(str_empty_character_literal_004acafc) : (char)character;
        has_content = 1;
    }
}
