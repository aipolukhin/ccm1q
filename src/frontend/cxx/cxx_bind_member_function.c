/* Prepend the owner derivation, materialize an inline source derivation when present, and copy the remaining table entries. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "type_queries.h"

int derivation_entry_count(SdsTypeHeader *type_header);
void cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner)
{
    const int entries_to_copy = derivation_entry_count(source_type);
    target_type->kind_qualifiers = source_type->kind_qualifiers;
    target_type->derivation_count = source_type->derivation_count + 1;
    const unsigned int base_kind = target_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    const int is_aggregate = base_kind >= 9 && base_kind <= 12;
    target_type->derivation_table = allocate_derivation_table(is_aggregate + target_type->derivation_count);
    target_type->derivation_index = 0;
    set_derivation_at(target_type, 0, SDS_DERIVATION_MEMBER_POINTER, (int)owner);

    if (source_type->derivation_count && source_type->derivation_index < 0) {
        const int inline_kind = -source_type->derivation_index;
        set_derivation(target_type, 1, inline_kind, 0);
        if (entries_to_copy)
            copy_derivations(target_type->derivation_table + 2,
                                          source_type->derivation_table, entries_to_copy);
        return;
    }
    if (entries_to_copy)
        copy_derivations(target_type->derivation_table + 1,
                                      source_type->derivation_table + source_type->derivation_index,
                                      entries_to_copy);
}
