/* Copies a preprocessing number through the same identifier, dot and exponent-sign tests, then pushes back the first nonmatching character. */
#include "compiler_abi.h"
#include "scanner_token_source.h"

void out_align(int alignment);
void out_char(int character);
int source_getc(void);
int src_push(int character);
extern unsigned char identifier_extra_char;
extern int ctype_maximum_bytes;
extern const unsigned short *native_ctype_table;
int lib_isctype(int character, int flags);
int copy_number_text(const ccm1q_scanner_token_view *token, int first_character)
{
    out_align(scanner_token_source_line(token));
    out_char(first_character);

    int after_exponent = 0;
    for (;;) {
        unsigned int character = source_getc();
        int is_alphanumeric = character < 0x80 &&
            (ctype_maximum_bytes <= 1 ? native_ctype_table[character] & 0x107
                                     : lib_isctype(character, 0x107));
        if (!is_alphanumeric && character != '_' && character != identifier_extra_char
            && character != '.' && !(after_exponent && (character == '+' || character == '-')))
            return src_push(character);
        out_char(character);
        after_exponent = character == 'E' || character == 'e';
    }
}
