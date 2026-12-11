/* 00441270. Record a bit-field in the current storage unit or align at a zero-width field. */
#include "ccm1q_raw.h"

extern void __cdecl flush_bit_fields(SdsNominalRecordCandidate **first_member, int *byte_count,
                                       signed char *used_bits, int allocation_mode) __asm__("FUN_004410e0");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *derivation_table_out, int entry_count) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *owner_record, SdsTypeHeaderCandidate *member_type,
                                     int member_flags) __asm__("FUN_004348a4");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *name,
                                                    char symbol_class, int hash_it) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a6894[] __asm__("DAT_004a6894");
extern char ccm1q_ref_004a6898[8] __asm__("DAT_004a6898");
extern char opt_50_dialect __asm__("DAT_004be690");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
void __cdecl declare_bit_field(SdsNominalRecordCandidate **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsNominalRecordCandidate *owner_record,
                                SdsTypeHeaderCandidate *member_type, int width, int member_flags) __asm__("FUN_00441270");

void __cdecl declare_bit_field(SdsNominalRecordCandidate **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsNominalRecordCandidate *owner_record,
                                SdsTypeHeaderCandidate *member_type, int width, int member_flags)
{
    enum { INT_KIND = 4, BIT_FIELD_KIND = 11, UNION_MODE = 6, MEMBER_RECORD = 98 };
    if (width)
    {
        if (width + *used_bits > 8 * int_type_width)
            flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
        member_type->kind_qualifiers = (member_type->kind_qualifiers & 0xf0) | BIT_FIELD_KIND;
        if (member_type->kind_qualifiers & 0x10)
            member_type->kind_qualifiers |= 0x20;
        member_type->derivation_count = 0;
        allocate_derivation_table((_DWORD *)&member_type->derivation_table, 1);
        member_type->derivation_index = 0;
        unsigned int mode_word = 1u | ((unsigned int)width << 8) | ((unsigned int)*used_bits << 16);
        set_derivation((int)member_type, 0, 0, mode_word);
        *used_bits += width;
        if (identifier_text)
        {
            int member_address = add_member_symbol(owner_record, member_type, member_flags);
            if (!*first_member)
                *first_member = (SdsNominalRecordCandidate *)member_address;
        }
        return;
    }

    SdsTypeHeaderCandidate alignment_type = {.kind_qualifiers = INT_KIND};
    int int_alignment = type_alignment(&alignment_type);
    flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
    char *marker_name = opt_50_dialect && nominal_record_unflagged() ? ccm1q_ref_004a6894 : ccm1q_ref_004a6898;
    _DWORD marker_address;
    _DWORD *marker_slot = ccm_create_internal_symbol(&marker_address, marker_name, MEMBER_RECORD, 0);
    SdsNominalRecordCandidate *marker = (SdsNominalRecordCandidate *)*marker_slot;
    marker->flags_08 |= 8u;
    marker->type_header_18.kind_qualifiers = INT_KIND;
    marker->type_header_18.derivation_count = 0;
    if (allocation_mode == UNION_MODE)
    {
        *(int *)&marker->flags_04 = 0;
    }
    else
    {
        int alignment_mask = int_alignment - 1;
        while (*byte_count & alignment_mask)
            ++*byte_count;
        *(int *)&marker->flags_04 = *byte_count;
    }
}
