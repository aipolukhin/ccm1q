/* 00467e8d. Initialise the three eight-register class-mask banks. */
#include "ccm1q_raw.h"
#include "target_profile.h"

extern SdsTargetProfile target_profile __asm__("DAT_004bd3f0");

extern unsigned short register_type_class_masks[24] __asm__("DAT_004bc590");
int init_register_class_masks(void) __asm__("FUN_00467e8d");

/* O(1) time and space for the fixed 24-entry mask table. */
int init_register_class_masks(void)
{
    unsigned short data_mask = (target_profile.cpu_flags & 0x80000000u) ? 0x3fff : 0x3fe3;
    for (int register_index = 0; register_index < 8; ++register_index)
        register_type_class_masks[register_index] = data_mask;
    for (int register_index = 8; register_index < 16; ++register_index)
        register_type_class_masks[register_index] = 3;
    for (int register_index = 16; register_index < 24; ++register_index)
        register_type_class_masks[register_index] = 0x2c1f;
    return data_mask;
}
