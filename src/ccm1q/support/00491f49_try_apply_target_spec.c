/* 00491f49. Apply a valid processor/option specification. An option-only
 * specification keeps the current processor. The caller chooses whether
 * to retain the current family's option bits. */
#include "ccm1q_raw.h"

extern const SdsTargetEntry target_table[] __asm__("PTR_s_68000_004ab950");
extern __int16 target_family_masks[4] __asm__("DAT_004abb78");
extern __int16 target_magic __asm__("DAT_004b5cc8");
extern int target_index_word __asm__("DAT_004b5ccc");
extern char m32r_target_prefix[] __asm__("DAT_004b5d10");
extern int __cdecl compare_folded_n(_BYTE *left, char *right, int count) __asm__("FUN_004926b4");
extern int __cdecl find_target_entry(char *name) __asm__("FUN_00491df2");
extern int __cdecl trgt_init(__int16 magic, int index) __asm__("FUN_004672e0");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
int __cdecl try_apply_target_spec(char *text, int replace_family_options) __asm__("FUN_00491f49");

int __cdecl try_apply_target_spec(char *text, int replace_family_options)
{
    unsigned short processor_bits = 0;
    unsigned short option_bits = 0;
    int processor_index = -1;
    unsigned int family = 0;
    int m32r = compare_folded_n((_BYTE *)text, m32r_target_prefix, 4) == 0;
    for (char *part = text; part && *part;) {
        int index = find_target_entry(part);
        if (index < 0)
            return 0;
        const SdsTargetEntry *entry = &target_table[index];
        if (family && entry->family != family)
            return 0;
        family = entry->family;

        if (entry->is_option) {
            option_bits |= entry->magic;
        } else {
            if (processor_bits)
                return 0;
            processor_bits = entry->magic;
            processor_index = index;
        }

        part = m32r ? NULL : lib_strchr(part, '/');
        if (part)
            ++part;
    }

    if (!processor_bits && !option_bits)
        return 0;
    unsigned short family_bits = family ? (unsigned short)target_family_masks[family] : 0;
    if (!processor_bits) {
        processor_bits = (unsigned short)target_magic & ~family_bits;
        processor_index = target_index_word;
    }
    if (!replace_family_options)
        option_bits |= (unsigned short)target_magic & family_bits;
    trgt_init((__int16)(processor_bits | option_bits), processor_index);
    return 1;
}
