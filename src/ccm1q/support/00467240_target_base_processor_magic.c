/* 00467240 finds the processor entry after masking the family's options.
 * Its secondary magic identifies the base processor when one is listed. */
#include "ccm1q_raw.h"

extern const SdsTargetEntry target_table[] __asm__("PTR_s_68000_004ab950");
extern __int16 target_family_masks[4] __asm__("DAT_004abb78");
unsigned short __cdecl target_base_processor_magic(unsigned short magic) __asm__("FUN_00467240");

unsigned short __cdecl target_base_processor_magic(unsigned short magic)
{
    for (const SdsTargetEntry *entry = target_table; entry->name; ++entry)
        if (!entry->is_option && (magic & ~(unsigned short)target_family_masks[entry->family]) == entry->magic)
            return entry->base_processor_magic;
    return 0;
}
