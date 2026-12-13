#include "compiler_abi.h"
#include "target_profile.h"

extern const SdsTargetEntry target_table[];
extern const unsigned short target_family_masks[TARGET_FAMILY_COUNT];
unsigned short __cdecl target_base_processor_magic(unsigned short magic);

unsigned short __cdecl target_base_processor_magic(unsigned short magic)
{
    for (const SdsTargetEntry *entry = target_table; entry->name; ++entry)
        if (!entry->is_option && (magic & ~target_family_masks[entry->family]) == entry->magic)
            return entry->base_processor_magic;
    return 0;
}
