/* Apply a valid processor/option specification. An option-only
 * specification keeps the current processor. The caller chooses whether
 * to retain the current family's option bits. */
#include "compiler_abi.h"
#include "target_profile.h"

extern const SdsTargetEntry target_table[];
extern const unsigned short target_family_masks[TARGET_FAMILY_COUNT];
extern short target_magic;
extern int target_index_word;
extern char m32r_target_prefix[];
extern int __cdecl compare_folded_n(unsigned char *left, char *right, int count);
extern int __cdecl find_target_entry(char *name);
extern int __cdecl trgt_init(short magic, int index);
extern char *__cdecl lib_strchr(const char *text, int character);
int __cdecl try_apply_target_spec(char *text, int replace_family_options);

int __cdecl try_apply_target_spec(char *text, int replace_family_options)
{
    unsigned short processor_bits = 0;
    unsigned short option_bits = 0;
    int processor_index = -1;
    unsigned int family = 0;
    int m32r = compare_folded_n((unsigned char *)text, m32r_target_prefix, 4) == 0;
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
    unsigned short family_bits = family ? target_family_masks[family] : 0;
    if (!processor_bits) {
        processor_bits = (unsigned short)target_magic & ~family_bits;
        processor_index = target_index_word;
    }
    if (!replace_family_options)
        option_bits |= (unsigned short)target_magic & family_bits;
    trgt_init((short)(processor_bits | option_bits), processor_index);
    return 1;
}
