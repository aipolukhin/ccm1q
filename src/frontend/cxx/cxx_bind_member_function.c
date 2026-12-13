/* Prepend the owner derivation, materialize an inline source derivation when present, and copy the remaining table entries. */
#include "compiler_abi.h"
extern int derivation_entry_count(SdsTypeHeader *type_header);
extern unsigned int *allocate_derivation_table(unsigned int *destination, int count);
extern int set_derivation_at(int header, int entry, int kind, int payload);
extern int set_derivation(int header, int entry, int kind, int payload);
extern void *copy_derivations(void *destination, const void *source, int entry_count);
int cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner)
{
    const int entries_to_copy = derivation_entry_count(source_type);
    target_type->kind_qualifiers = source_type->kind_qualifiers;
    target_type->derivation_count = source_type->derivation_count + 1;
    const unsigned int base_kind = target_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    const int is_aggregate = base_kind >= 9 && base_kind <= 12;
    allocate_derivation_table((unsigned int *)&target_type->derivation_table, is_aggregate + target_type->derivation_count);
    target_type->derivation_index = 0;
    set_derivation_at((int)target_type, 0, 16, (int)owner);

    if (source_type->derivation_count && source_type->derivation_index < 0) {
        const int inline_kind = -source_type->derivation_index;
        const int result = set_derivation((int)target_type, 1, inline_kind, 0);
        if (entries_to_copy)
            return (int)copy_derivations(target_type->derivation_table + 2,
                                          source_type->derivation_table, entries_to_copy);
        return result;
    }
    if (entries_to_copy)
        return (int)copy_derivations(target_type->derivation_table + 1,
                                      source_type->derivation_table + source_type->derivation_index,
                                      entries_to_copy);
    return source_type->derivation_count ? source_type->derivation_index : (int)source_type;
}
