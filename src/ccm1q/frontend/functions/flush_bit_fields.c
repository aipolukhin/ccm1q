/* Assign pending bit-field members to one storage unit and clear the pending state. */
#include "compiler_abi.h"

extern short short_type_width;
extern short char_type_width;
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header,
                                           int allocation_mode, void **diagnostic_context);
extern short ccm_type_widths[];
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl set_derivation(int header, int entry, int kind, int payload);
void __cdecl flush_bit_fields(SdsSymbol **first_member, int *byte_count,
                               signed char *used_bits, int allocation_mode);

/* O(n) time for n pending members and O(1) additional space. */
void __cdecl flush_bit_fields(SdsSymbol **first_member, int *byte_count,
                               signed char *used_bits, int allocation_mode)
{
    enum { CHAR_KIND = 2, SHORT_KIND = 3, INT_KIND = 4, MEMBER_RECORD = 98 };
    if (!*used_bits)
        return;

    int unit_kind = CHAR_KIND;
    if (*used_bits > 8 * char_type_width)
        unit_kind = *used_bits > 8 * short_type_width ? INT_KIND : SHORT_KIND;
    SdsTypeHeader unit_type = {.kind_qualifiers = unit_kind};
    int unit_offset = allocate_member_offset(byte_count, &unit_type, allocation_mode, 0);
    int unit_bytes = ccm_type_widths[unit_kind];

    while (*first_member)
    {
        SdsSymbol *member = *first_member;
        if (member->record_class != MEMBER_RECORD)
            break;

        /* The word at +0x04 holds the offset for a member record. */
        member->signed_payload = unit_offset;
        *first_member = member->next;
        if (unit_bytes != 1)
        {
            unsigned int mode = ccm_header_mode_word(&member->type_header);
            set_derivation((int)&member->type_header, 0, 0,
                           unit_bytes | (mode & 0x00ffff00u));
        }
    }
    *first_member = 0;
    *used_bits = 0;
}
