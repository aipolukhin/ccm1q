/* Clones the member-pointer operand and gives it the leading field type of its function or data member-pointer representation. The eventual callers discard EAX. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader cxx_member_function_pointer_address_type;
extern SdsTypeHeader cxx_member_data_pointer_offset_type;
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);

void __cdecl cxx_lower_member_pointer_condition(SdsExpression **operand_slot);

void __cdecl cxx_lower_member_pointer_condition(SdsExpression **operand_slot)
{
    SdsTypeHeader *storage_type;
    if (derivation_kind_at(&(*operand_slot)->type_header, 1) == 2)
        storage_type = &cxx_member_function_pointer_address_type;
    else
        storage_type = &cxx_member_data_pointer_offset_type;

    const SdsSymbol *const *storage_record =
            (const SdsSymbol *const *)ccm_function_descriptor(storage_type);
    const SdsSymbol *record = *storage_record;
    *operand_slot = backend_copy_expression_node(*operand_slot);
    copy_words8(&(*operand_slot)->type_header.kind_qualifiers,
                                          (unsigned int *)&record->type_header.kind_qualifiers);
}
