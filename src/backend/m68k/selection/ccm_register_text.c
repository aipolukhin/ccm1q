/* Select the register's assembler name or its deferred placeholder. */
#include "compiler_abi.h"

extern char *register_placeholders[];
extern char *register_names[];
extern char shift_registers;
char *__cdecl ccm_register_text(unsigned char register_index);

char *__cdecl ccm_register_text(unsigned char register_index)
{
    return shift_registers ? register_placeholders[register_index] : register_names[register_index];
}
