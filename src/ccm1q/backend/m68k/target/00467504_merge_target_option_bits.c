/* 00467504. Add the selected option's flags to the current processor profile. */
#include "ccm1q_raw.h"
#include "target_profile.h"

int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits) __asm__("FUN_00467504");

int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits)
{
    profile->magic |= matched_bits;
    profile->option_flags_04 |= option->profile.option_flags_04;
    profile->option_flags_06 |= option->profile.option_flags_06;
    profile->option_flags_08 |= option->profile.option_flags_08;
    unsigned int option_cpu_flags = option->profile.cpu_flags;
    profile->cpu_flags |= option_cpu_flags;
    return (int)option_cpu_flags;
}
