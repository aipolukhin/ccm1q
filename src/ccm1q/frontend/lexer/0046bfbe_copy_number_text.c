/* 0046bfbe copy_number_text (READ: IDA. Copies a preprocessing number through the same identifier, dot and exponent-sign tests, then pushes back the first nonmatching character.) */
#include "ccm1q_raw.h"
#include "scanner_token_source.h"

extern void __cdecl out_align(int alignment) __asm__("FUN_00419cb0");
extern void __cdecl out_char(int character) __asm__("FUN_00419ce0");
extern int source_getc(void) __asm__("FUN_004197dc");
extern int __cdecl src_push(int character) __asm__("FUN_00419975");
extern unsigned char identifier_extra_char __asm__("DAT_004b54ac");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern const unsigned short *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int character, int flags) __asm__("__isctype");
int __cdecl copy_number_text(const ccm1q_scanner_token_view *token, int first_character) __asm__("FUN_0046bfbe");

int __cdecl copy_number_text(const ccm1q_scanner_token_view *token, int first_character)
{
    out_align(scanner_token_source_line(token));
    out_char(first_character);

    int after_exponent = 0;
    for (;;) {
        unsigned int character = source_getc();
        int is_alphanumeric = character < 0x80 &&
            (lib_mb_cur_max <= 1 ? lib_pctype[character] & 0x107
                                     : lib_isctype(character, 0x107));
        if (!is_alphanumeric && character != '_' && character != identifier_extra_char
            && character != '.' && !(after_exponent && (character == '+' || character == '-')))
            return src_push(character);
        out_char(character);
        after_exponent = character == 'E' || character == 'e';
    }
}
