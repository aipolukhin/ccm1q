/* Emit the encoded floating constant in the selected assembler section. */
#include "compiler_abi.h"

extern int __cdecl select_section(int section);
extern int __cdecl put_data_directive(int word_width);
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);
extern int __cdecl put_number(unsigned int number);
extern int __cdecl lib_flsbuf(int character, FILE *stream);
extern FILE *asm_output;
extern char byte_order_flag;
void __cdecl emit_float_constant(int section, unsigned int *words, int width);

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
