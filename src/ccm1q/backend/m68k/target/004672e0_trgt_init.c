/* 004672e0. Load the base processor profile and combine its selected options. */
#include "ccm1q_raw.h"
#include "target_profile.h"

extern SdsTargetProfile target_profile __asm__("DAT_004bd3f0");
int __cdecl merge_target_option_bits(SdsTargetProfile *profile, const SdsTargetProfileEntry *option,
                                     unsigned short matched_bits) __asm__("FUN_00467504");

extern const SdsTargetProfileEntry target_processor_table[] __asm__("PTR_DAT_004abd60");
extern const SdsTargetProfileEntry target_option_table[] __asm__("PTR_DAT_004abf30");
extern const SdsTargetEntry target_table[] __asm__("PTR_s_68000_004ab950");
extern unsigned char target_family_filter __asm__("DAT_004b5cd0");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_missing_default_profile[] __asm__("s_trgt_init_004ac5d0");
extern char str_missing_target_index[] __asm__("s_trgt_init_004ac5dc");
extern unsigned short target_magic __asm__("DAT_004b5cc8");
extern int target_index_word __asm__("DAT_004b5ccc");
int __cdecl trgt_init(unsigned short magic, int target_index) __asm__("FUN_004672e0");

/* O(P + O + T) time and O(1) space for P processor selectors, O option
 * selectors, and T entries in the target name table. */
int __cdecl trgt_init(unsigned short magic, int target_index)
{
    unsigned short processor_magic = magic & 0xbff3;
    const SdsTargetProfileEntry *processor = target_processor_table;

    for (;;)
    {
        if (!processor->selectors)
        {
            unsigned short default_magic = target_family_filter == 2 ? 0x0a00 : 0x0510;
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
