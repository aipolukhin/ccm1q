/* 0046b864 copy_white_and_comments (READ: IDA. Copies source spacing and comments with the original five scanner states, newline handling and nested and unterminated comment diagnostics.) */
#include "ccm1q_raw.h"

extern void __cdecl out_spaces(void) __asm__("FUN_00419cc8");
extern void __cdecl out_char(int character) __asm__("FUN_00419ce0");
extern int source_getc(void) __asm__("FUN_004197dc");
extern int source_char_line(void) __asm__("FUN_004197ac");
extern int __cdecl src_push(int character) __asm__("FUN_00419975");
extern BOOL line_comments_allowed(void) __asm__("FUN_00418bd2");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern int __cdecl ccm_pragma_warning(char *message) __asm__("FUN_00490030");
extern int __cdecl lib_isctype(int character, int flags) __asm__("__isctype");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern const unsigned short *lib_pctype __asm__("PTR_DAT_004b6310");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern int newline_seen __asm__("DAT_004acae0");
extern char copy_source_spacing __asm__("DAT_004a3a54");
extern char copy_source_comments __asm__("DAT_004a3a58");
extern char str_comment_not_terminated[] __asm__("s_comment_not_terminated_004a00d0");
extern char ccm1q_ref_004a00e8 __asm__("DAT_004a00e8");
int __cdecl copy_white_and_comments(int first_character) __asm__("FUN_0046b864");

int __cdecl copy_white_and_comments(int first_character)
{
    enum {
        WHITESPACE, BLOCK_COMMENT, COMMENT_SLASH, COMMENT_STAR, LINE_COMMENT
    } state = WHITESPACE;
    int saw_newline = 0;
    int copied_comment = 0;
    unsigned int character;

    out_spaces();
    if (first_character == 99 || first_character == 67) {
        state = first_character == 99 ? BLOCK_COMMENT : LINE_COMMENT;
        if (copy_source_comments) {
            out_char('/');
            out_char(state == BLOCK_COMMENT ? '*' : '/');
            copied_comment = 1;
        }
    } else {
        saw_newline = first_character == '\n';
        if (copy_source_spacing)
            out_char(first_character);
    }

    for (;;) {
        character = source_getc();
        switch (state) {
        case WHITESPACE:
            if (character == '/') {
                int next_character = source_getc();
                if (next_character == '*' || (next_character == '/' && line_comments_allowed())) {
                    if (copy_source_comments) {
                        out_char('/');
                        out_char(next_character);
                        copied_comment = 1;
                    }
                    state = next_character == '*' ? BLOCK_COMMENT : LINE_COMMENT;
                    continue;
                }
                src_push(next_character);
            }
            if (character < 0x80 &&
                (lib_mb_cur_max <= 1 ? lib_pctype[character] & 8
                                         : lib_isctype(character, 8))) {
                if (character == '\n')
                    saw_newline = 1;
                if (copy_source_spacing)
                    out_char(character);
                continue;
            }
            goto finish;
        case BLOCK_COMMENT:
        case COMMENT_SLASH:
        case COMMENT_STAR:
            if (character == (unsigned int)-1)
                goto unterminated_comment;
            if (copy_source_comments)
                out_char(character);
            if (state == BLOCK_COMMENT) {
                if (character == '/')
                    state = COMMENT_SLASH;
                else if (character == '*')
                    state = COMMENT_STAR;
            } else if (state == COMMENT_SLASH) {
                if (character == '*') {
                    diagnostic_position = source_char_line();
                    ccm_pragma_warning(&ccm1q_ref_004a00e8);
                    state = COMMENT_STAR;
                } else if (character != '/') {
                    state = BLOCK_COMMENT;
                }
            } else if (character == '/') {
                state = WHITESPACE;
            } else if (character != '*') {
                state = BLOCK_COMMENT;
            }
            break;
        case LINE_COMMENT:
            if (character == (unsigned int)-1)
                goto finish;
            if (character == '\n') {
                saw_newline = 1;
                state = WHITESPACE;
            }
            if (copy_source_comments)
                out_char(character);
            break;
        }
    }

unterminated_comment:
    diagnostic_position = source_char_line();
    ccm_raw_template_message(str_comment_not_terminated);
    if (copy_source_comments) {
        out_char('*');
        out_char('/');
    }
finish:
    src_push(character);
    int result = copy_source_spacing;
    if (!result) {
        if (saw_newline)
            out_char('\n');
        else if (!copied_comment)
            out_char(' ');
    }
    if (saw_newline)
        newline_seen = 1;
    return result;
}
