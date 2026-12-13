/* Initialise the three eight-register class-mask banks. */
#include "compiler_abi.h"
#include "target_profile.h"
#include "instruction_rules.h"

extern unsigned short register_type_class_masks[24];
int init_register_class_masks(void);

/* O(1) time and space for the fixed 24-entry mask table. */
int init_register_class_masks(void)
{
    unsigned short data_mask = M68K_REGISTER_ALL_OPERATIONS;
    if (!(target_profile.cpu_flags & M68K_CPU_LONG_MULTIPLY_DIVIDE))
        data_mask &= ~(M68K_REGISTER_MULTIPLY_ASSIGN | M68K_REGISTER_DIVIDE_ASSIGN |
                       M68K_REGISTER_REMAINDER_ASSIGN);
    for (int register_index = 0; register_index < 8; ++register_index)
        register_type_class_masks[register_index] = data_mask;
    for (int register_index = 8; register_index < 16; ++register_index)
        register_type_class_masks[register_index] =
            M68K_REGISTER_ADD_ASSIGN | M68K_REGISTER_SUBTRACT_ASSIGN;
    for (int register_index = 16; register_index < 24; ++register_index)
        register_type_class_masks[register_index] =
            M68K_REGISTER_ADD_ASSIGN | M68K_REGISTER_SUBTRACT_ASSIGN |
            M68K_REGISTER_MULTIPLY_ASSIGN | M68K_REGISTER_DIVIDE_ASSIGN |
            M68K_REGISTER_REMAINDER_ASSIGN | M68K_REGISTER_NEGATE_IN_PLACE |
            M68K_REGISTER_COMPLEMENT_IN_PLACE | M68K_REGISTER_EXTEND_IN_PLACE;
    return data_mask;
}
