/* Select the register's assembler name or its deferred placeholder. */
#include "compiler_abi.h"
#include "register_text.h"

extern char shift_registers;
const char *ccm_register_text(unsigned char register_index)
{
    return shift_registers ? register_placeholders[register_index] : register_names[register_index];
}
