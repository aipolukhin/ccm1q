/* 00449c4e. Emit the encoded floating constant in the selected assembler section. */
#include "ccm1q_raw.h"

extern int __cdecl select_section(int section) __asm__("FUN_00454ad8");
extern int __cdecl put_data_directive(int word_width) __asm__("FUN_0043e2d0");
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words) __asm__("FUN_00493705");
extern int __cdecl put_number(unsigned int number) __asm__("FUN_004546b6");
extern int __cdecl lib_flsbuf(int character, FILE *stream) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char byte_order_flag __asm__("DAT_004bdb03");
void __cdecl emit_float_constant(int section, unsigned int *words, int width) __asm__("FUN_00449c4e");

void __cdecl emit_float_constant(int section, unsigned int *words, int width)
{
    select_section(section);
    put_data_directive(4);
    if (width == 4)
    {
        unsigned int single_word;
        ccm_narrow_float_encoding(&single_word, words);
        put_number(single_word);
    }
    else if (width == 8)
    {
        int first = byte_order_flag != 0;
        put_number(words[first]);
        if (--asm_output->_cnt < 0)
            lib_flsbuf(',', asm_output);
        else
            *asm_output->_ptr++ = ',';
        put_number(words[!first]);
    }

    if (--asm_output->_cnt < 0)
        lib_flsbuf('\n', asm_output);
    else
        *asm_output->_ptr++ = '\n';
}
