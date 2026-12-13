/* Copies a preprocessing number through the same identifier, dot and exponent-sign tests, then pushes back the first nonmatching character. */
#include "compiler_abi.h"
#include "scanner_token_source.h"

extern void __cdecl out_align(int alignment);
extern void __cdecl out_char(int character);
extern int source_getc(void);
extern int __cdecl src_push(int character);
extern unsigned char identifier_extra_char;
extern int lib_mb_cur_max;
extern const unsigned short *lib_pctype;
extern int __cdecl lib_isctype(int character, int flags);
int __cdecl copy_number_text(const ccm1q_scanner_token_view *token, int first_character);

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
