/* Record a bit-field in the current storage unit or align at a zero-width field. */
#include "compiler_abi.h"
#include "options_file.h"

extern void __cdecl flush_bit_fields(SdsSymbol **first_member, int *byte_count,
                                       signed char *used_bits, int allocation_mode);
extern short int_type_width;
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *derivation_table_out, int entry_count);
extern int __cdecl set_derivation(int header, int entry, int kind, int payload);
extern char identifier_text;
extern int __cdecl add_member_symbol(SdsSymbol *owner_record, SdsTypeHeader *member_type,
                                     int member_flags);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *name,
                                                    char symbol_class, int hash_it);
extern char anonymous_bit_field_alignment_marker[];
extern char anonymous_c_bit_field_alignment_name[8];
extern int nominal_record_unflagged();
void __cdecl declare_bit_field(SdsSymbol **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsSymbol *owner_record,
                                SdsTypeHeader *member_type, int width, int member_flags);

void __cdecl declare_bit_field(SdsSymbol **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsSymbol *owner_record,
                                SdsTypeHeader *member_type, int width, int member_flags)
{
    enum { INT_KIND = 4, BIT_FIELD_KIND = 11, UNION_MODE = 6, MEMBER_RECORD = 98 };
    if (width)
    {
        if (width + *used_bits > 8 * int_type_width)
            flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
        member_type->kind_qualifiers = (member_type->kind_qualifiers & 0xf0) | BIT_FIELD_KIND;
        if (member_type->kind_qualifiers & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS)
            member_type->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
        member_type->derivation_count = 0;
        allocate_derivation_table((unsigned int *)&member_type->derivation_table, 1);
        member_type->derivation_index = 0;
        unsigned int mode_word = 1u | ((unsigned int)width << 8) | ((unsigned int)*used_bits << 16);
        set_derivation((int)member_type, 0, 0, mode_word);
        *used_bits += width;
        if (identifier_text)
        {
            int member_address = add_member_symbol(owner_record, member_type, member_flags);
            if (!*first_member)
                *first_member = (SdsSymbol *)member_address;
        }
        return;
    }

    SdsTypeHeader alignment_type = {.kind_qualifiers = INT_KIND};
    int int_alignment = type_alignment(&alignment_type);
    flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
    char *marker_name = compiler_options.dialect && nominal_record_unflagged() ? anonymous_bit_field_alignment_marker : anonymous_c_bit_field_alignment_name;
    unsigned int marker_address;
    unsigned int *marker_slot = ccm_create_internal_symbol(&marker_address, marker_name, MEMBER_RECORD, 0);
    SdsSymbol *marker = (SdsSymbol *)*marker_slot;
    marker->flags |= 8u;
    marker->type_header.kind_qualifiers = INT_KIND;
    marker->type_header.derivation_count = 0;
    if (allocation_mode == UNION_MODE)
    {
        marker->signed_payload = 0;
    }
    else
    {
        int alignment_mask = int_alignment - 1;
        while (*byte_count & alignment_mask)
            ++*byte_count;
        marker->signed_payload = *byte_count;
    }
}
