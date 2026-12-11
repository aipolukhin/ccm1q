/* 004410e0. Assign pending bit-field members to one storage unit and clear the pending state. */
#include "ccm1q_raw.h"

extern __int16 short_type_width __asm__("DAT_004bdb86");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header,
                                           int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");
void __cdecl flush_bit_fields(SdsNominalRecordCandidate **first_member, int *byte_count,
                               signed char *used_bits, int allocation_mode) __asm__("FUN_004410e0");

/* O(n) time for n pending members and O(1) additional space. */
void __cdecl flush_bit_fields(SdsNominalRecordCandidate **first_member, int *byte_count,
                               signed char *used_bits, int allocation_mode)
{
    enum { CHAR_KIND = 2, SHORT_KIND = 3, INT_KIND = 4, MEMBER_RECORD = 98 };
    if (!*used_bits)
        return;

    int unit_kind = CHAR_KIND;
    if (*used_bits > 8 * char_type_width)
        unit_kind = *used_bits > 8 * short_type_width ? INT_KIND : SHORT_KIND;
    SdsTypeHeaderCandidate unit_type = {.kind_qualifiers = unit_kind};
    int unit_offset = allocate_member_offset(byte_count, &unit_type, allocation_mode, nullptr);
    int unit_bytes = ccm_type_widths[unit_kind];

    while (*first_member)
    {
        SdsNominalRecordCandidate *member = *first_member;
        if (member->record_class_14 != MEMBER_RECORD)
            break;

        /* The word at +0x04 holds the offset for a member record. */
        *(int *)&member->flags_04 = unit_offset;
        *first_member = member->next;
        if (unit_bytes != 1)
        {
            unsigned int mode = ccm_header_mode_word(&member->type_header_18);
            set_derivation((int)&member->type_header_18, 0, 0,
                           unit_bytes | (mode & 0x00ffff00u));
        }
    }
    *first_member = nullptr;
    *used_bits = 0;
}
