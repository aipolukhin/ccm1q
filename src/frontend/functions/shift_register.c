/* Cache a scratch substitution and transfer the register's usage. */
#include "compiler_abi.h"

extern int register_shift_map[24];
extern int __cdecl scratch_substitute(int register_index, unsigned int busy_mask);
extern unsigned int scratch_registers_used;
extern unsigned int register_masks[24];
extern unsigned int registers_taken;
int __cdecl shift_register(int register_index);

int __cdecl shift_register(int register_index)
{
    int mapped_register = register_shift_map[register_index];
    if (mapped_register != register_index)
        return mapped_register;

    int substitute = scratch_substitute(register_index, scratch_registers_used);
    if (substitute == -1)
        return register_index;

    unsigned int previous_mask = register_masks[register_index];
    register_shift_map[register_index] = substitute;
    scratch_registers_used |= register_masks[substitute];
    scratch_registers_used &= ~previous_mask;
    registers_taken &= ~previous_mask;
    return substitute;
}
