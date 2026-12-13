/* Load the base processor profile and combine its selected options. */
#include "compiler_abi.h"
#include "target_profile.h"

int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits);

extern const SdsTargetProfileEntry target_processor_table[];
extern const SdsTargetProfileEntry target_option_table[];
extern const SdsTargetEntry target_table[];
extern unsigned char target_family_filter;
extern char __cdecl ccm_template_error(char *message);
extern char str_missing_default_profile[];
extern char str_missing_target_index[];
extern unsigned short target_magic;
extern int target_index_word;
int __cdecl trgt_init(unsigned short magic, int target_index);

/* O(P + O + T) time and O(1) space for P processor selectors, O option
 * selectors, and T entries in the target name table. */
int __cdecl trgt_init(unsigned short magic, int target_index)
{
    unsigned short processor_magic = magic & TARGET_MAGIC_PROCESSOR_MASK;
    const SdsTargetProfileEntry *processor = target_processor_table;

    for (;;)
    {
        if (!processor->selectors)
        {
            unsigned short default_magic = target_family_filter == TARGET_FAMILY_COLDFIRE
                ? TARGET_MAGIC_DEFAULT_COLDFIRE : TARGET_MAGIC_M68000;
            if (default_magic == processor_magic)
            {
                ccm_template_error(str_missing_default_profile);
                return 0;
            }
            processor_magic = magic = default_magic;
            processor = target_processor_table;
        }
        else
        {
            const unsigned short *selector = processor->selectors;
            while (*selector && *selector != processor_magic)
                ++selector;
            if (*selector)
                break;
            ++processor;
        }
    }

    target_profile = processor->profile;
    target_profile.magic = processor_magic;
    for (const SdsTargetProfileEntry *option = target_option_table; option->selectors; ++option)
    {
        for (const unsigned short *selector = option->selectors; *selector; ++selector)
        {
            if (*selector & magic)
            {
                /* The entire first matching selector is merged. */
                merge_target_option_bits(&target_profile, option, *selector);
                break;
            }
        }
    }

    if (target_index < 0)
    {
        target_index = 0;
        while (target_table[target_index].magic && target_table[target_index].magic != processor_magic)
            ++target_index;
        if (!target_table[target_index].magic)
        {
            ccm_template_error(str_missing_target_index);
            return 0;
        }
    }

    target_profile.target_index = (unsigned char)target_index;
    target_magic = target_profile.magic;
    target_index_word = target_profile.target_index;
    return target_index_word;
}
