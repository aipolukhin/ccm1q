/* Add the selected option's flags to the current processor profile. */
#include "compiler_abi.h"
#include "target_profile.h"

int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits);

int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits)
{
    profile->magic |= matched_bits;
    profile->instruction_features |= option->profile.instruction_features;
    profile->addressing_features |= option->profile.addressing_features;
    profile->auxiliary_features |= option->profile.auxiliary_features;
    unsigned int option_cpu_flags = option->profile.cpu_flags;
    profile->cpu_flags |= option_cpu_flags;
    return (int)option_cpu_flags;
}
