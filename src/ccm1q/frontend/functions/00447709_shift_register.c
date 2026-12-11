/* 00447709. Cache a scratch substitution and transfer the register's usage. */
#include "ccm1q_raw.h"

extern int register_shift_map[24] __asm__("DAT_004bd400");
extern int __cdecl scratch_substitute(int register_index, unsigned int busy_mask) __asm__("FUN_0046800a");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int registers_taken __asm__("DAT_004bdc24");
int __cdecl shift_register(int register_index) __asm__("FUN_00447709");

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
