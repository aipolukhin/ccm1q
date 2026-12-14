/* Record a bit-field in the current storage unit or align at a zero-width field. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "symbol_kinds.h"
#include "declarator_types.h"
#include "options_file.h"

void flush_bit_fields(SdsSymbol **first_member, int *byte_count,
                                       signed char *used_bits, int allocation_mode);
extern short int_type_width;
extern char identifier_text;
extern char anonymous_bit_field_alignment_marker[];
extern char anonymous_c_bit_field_alignment_name[8];
int nominal_record_unflagged(void);
void declare_bit_field(SdsSymbol **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsSymbol *owner_record,
                                SdsTypeHeader *member_type, int width, int member_flags);

void declare_bit_field(SdsSymbol **first_member, int *byte_count, signed char *used_bits,
                                int allocation_mode, SdsSymbol *owner_record,
                                SdsTypeHeader *member_type, int width, int member_flags)
{
    if (width)
    {
        if (width + *used_bits > 8 * int_type_width)
            flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
        member_type->kind_qualifiers = (member_type->kind_qualifiers & ~CCM1Q_TYPE_BASE_MASK) | CCM1Q_TYPE_KIND_BIT_FIELD;
        if (member_type->kind_qualifiers & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS)
            member_type->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
        member_type->derivation_count = 0;
        member_type->derivation_table = allocate_derivation_table(1);
        member_type->derivation_index = 0;
        unsigned int mode_word = 1u | ((unsigned int)width << 8) | ((unsigned int)*used_bits << 16);
        set_derivation(member_type, 0, 0, mode_word);
        *used_bits += width;
        if (identifier_text)
        {
            SdsSymbol *member = add_member_symbol(owner_record, member_type, member_flags);
            if (!*first_member)
                *first_member = member;
        }
        return;
    }

    SdsTypeHeader alignment_type = {.kind_qualifiers = CCM1Q_TYPE_KIND_INT};
    int int_alignment = type_alignment(&alignment_type);
    flush_bit_fields(first_member, byte_count, used_bits, allocation_mode);
    char *marker_name = compiler_options.dialect && nominal_record_unflagged() ? anonymous_bit_field_alignment_marker : anonymous_c_bit_field_alignment_name;
    SdsSymbol *marker = ccm_create_internal_symbol(marker_name, SDS_SYMBOL_MEMBER, 0);
    marker->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    marker->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    marker->type_header.derivation_count = 0;
    if (allocation_mode == SDS_LAYOUT_UNION_MEMBER)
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
