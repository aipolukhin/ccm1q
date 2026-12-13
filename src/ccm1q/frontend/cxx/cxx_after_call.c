/* Normalizes reference call results and materializes class and member-pointer results. All callers discard the incidental EAX value. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl cxx_reference_to_pointer_type(unsigned int *source_type, int destination_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_function_pointer_adjusted_type;
extern SdsTypeHeader cxx_member_function_pointer_address_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_offset_type;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *object_type);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl cxx_complete_temporary_initialization(SdsSymbol *, SdsExpression *);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);

void __cdecl cxx_after_call(SdsExpression **result_slot);

void __cdecl cxx_after_call(SdsExpression **result_slot)
{
    SdsTypeHeader *result_type = &(*result_slot)->type_header;
    if (derivation_has_kind8(result_type)) {
        cxx_reference_to_pointer_type(&result_type->kind_qualifiers, (int)result_type);
        *result_slot = make_indirection(*result_slot);
    } else if (derivation_has_kind16(result_type)) {
        SdsTypeHeader member_type;
        SdsTypeHeader pointee_type;
        SdsTypeHeader *storage_type;

        copy_words8(&member_type.kind_qualifiers, &result_type->kind_qualifiers);
        ccm_header_base_step(&member_type, &pointee_type);
        const SdsTypeDescriptor *member_descriptor = struct_descriptor(&member_type);
        *result_slot = backend_copy_expression_node(*result_slot);
        if (header_is_function(&pointee_type)) {
            if (member_descriptor->pointer_storage_flags & 4)
                storage_type = &cxx_member_function_pointer_virtual_base_type;
            else if (member_descriptor->pointer_storage_flags & 2)
                storage_type = &cxx_member_function_pointer_adjusted_type;
            else
                storage_type = &cxx_member_function_pointer_address_type;
        } else {
            storage_type = (member_descriptor->pointer_storage_flags & 4) ? &cxx_member_data_pointer_virtual_base_type : &cxx_member_data_pointer_offset_type;
        }

        /* Evaluate the call in the physical representation and yield the
              temporary through a node carrying the declared member-pointer type. */
        copy_words8(&(*result_slot)->type_header.kind_qualifiers, &storage_type->kind_qualifiers);
        SdsExpression *storage = make_temporary(storage_type);
        SdsExpression *typed_result = copy_expression_tree(&storage->type_header.kind_qualifiers);
        copy_words8(&typed_result->type_header.kind_qualifiers, &member_type.kind_qualifiers);
        SdsExpression *assignment = make_assignment(EXPR_ASSIGN, storage, *result_slot);
        *result_slot = make_comma_expression(EXPR_COMMA, assignment, typed_result);
    } else if (is_struct_or_union_type(result_type)) {
        SdsTypeHeader object_type;
        copy_words8(&object_type.kind_qualifiers, &result_type->kind_qualifiers);
        SdsSymbol *temporary = cxx_make_object_temporary(&object_type);
        SdsExpression *call_result = *result_slot;
        SdsExpression *temporary_symbol = make_variable_node((int)temporary);
        SdsExpression *destination = make_indirection(temporary_symbol);
        SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, call_result);
        *result_slot = cxx_complete_temporary_initialization(temporary, assignment);
    }
}
