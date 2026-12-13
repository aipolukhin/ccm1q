/* Choose an available scratch register in the original register bank. */
#include "compiler_abi.h"

extern unsigned int scratch_registers;
extern unsigned int register_masks[24];
int __cdecl scratch_substitute(int register_index, unsigned int busy_mask);

int __cdecl scratch_substitute(int register_index, unsigned int busy_mask)
{
    if (!(~busy_mask & scratch_registers) || (unsigned int)register_index >= 24
        || (register_masks[register_index] & scratch_registers))
        return -1;

    /* Data, address and floating-point banks each prefer register 1 over 0. */
    int bank_start = register_index & ~7;
    if (!(register_masks[bank_start + 1] & busy_mask))
        return bank_start + 1;
    if (!(register_masks[bank_start] & busy_mask))
        return bank_start;
    return -1;
}
