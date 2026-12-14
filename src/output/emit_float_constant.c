/* Emit the encoded floating constant in the selected assembler section. */
#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

unsigned int ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);
extern char byte_order_flag;
void emit_float_constant(int section, unsigned int *words, int width)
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
        stream_write_byte(asm_output, ',');
        put_number(words[!first]);
    }

    stream_write_byte(asm_output, '\n');
}
