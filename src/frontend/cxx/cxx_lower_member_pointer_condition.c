/* Copy a member-pointer operand and use the type of its leading field. */
#include "compiler_abi.h"
#include "record_copy.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader cxx_member_function_pointer_address_type;
extern SdsTypeHeader cxx_member_data_pointer_offset_type;
int derivation_kind_at(SdsTypeHeader *type_header, int index);
SdsExpression *backend_copy_expression_node(const void *);

void cxx_lower_member_pointer_condition(SdsExpression **operand_slot)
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
    copy_type_header(&(*operand_slot)->type_header.kind_qualifiers,
                                          &record->type_header.kind_qualifiers);
}
