/* 00416470 cxx_after_call (READ: IDA. Normalizes reference call results and materializes class and member-pointer results. All callers discard the incidental EAX value.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_reference_to_pointer_type(_DWORD *source_type, int destination_type) __asm__("FUN_0042fe27");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_adjusted_type __asm__("DAT_004a8080");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_address_type __asm__("DAT_004a8078");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_offset_type __asm__("DAT_004a8090");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *object_type) __asm__("FUN_0043be14");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(SdsNominalRecordCandidate *, SdsNodeCandidate *) __asm__("FUN_0043beda");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");

void __cdecl cxx_after_call(SdsNodeCandidate **result_slot) __asm__("FUN_00416470");

void __cdecl cxx_after_call(SdsNodeCandidate **result_slot)
{
    SdsTypeHeaderCandidate *result_type = &(*result_slot)->type_header;
    if (derivation_has_kind8(result_type)) {
        cxx_reference_to_pointer_type(&result_type->kind_qualifiers, (int)result_type);
        *result_slot = make_indirection(*result_slot);
    } else if (derivation_has_kind16(result_type)) {
        SdsTypeHeaderCandidate member_type;
        SdsTypeHeaderCandidate pointee_type;
        SdsTypeHeaderCandidate *storage_type;

        copy_words8(&member_type.kind_qualifiers, &result_type->kind_qualifiers);
        ccm_header_base_step(&member_type, &pointee_type);
        const SdsTypeDescriptorCandidate *member_descriptor = struct_descriptor(&member_type);
        *result_slot = backend_copy_expression_node(*result_slot);
        if (header_is_function(&pointee_type)) {
            if (member_descriptor->pointer_storage_flags_0b & 4)
                storage_type = &cxx_member_function_pointer_virtual_base_type;
            else if (member_descriptor->pointer_storage_flags_0b & 2)
                storage_type = &cxx_member_function_pointer_adjusted_type;
            else
                storage_type = &cxx_member_function_pointer_address_type;
        } else {
            storage_type = (member_descriptor->pointer_storage_flags_0b & 4) ? &cxx_member_data_pointer_virtual_base_type : &cxx_member_data_pointer_offset_type;
        }

        /* Evaluate the call in the physical representation and yield the
              temporary through a node carrying the declared member-pointer type. */
        copy_words8(&(*result_slot)->type_header.kind_qualifiers, &storage_type->kind_qualifiers);
        SdsNodeCandidate *storage = make_temporary(storage_type);
        SdsNodeCandidate *typed_result = copy_expression_tree(&storage->type_header.kind_qualifiers);
        copy_words8(&typed_result->type_header.kind_qualifiers, &member_type.kind_qualifiers);
        SdsNodeCandidate *assignment = make_assignment(51, storage, *result_slot);
        *result_slot = ccm1q_construct_49_50(49, assignment, typed_result);
    } else if (is_struct_or_union_type(result_type)) {
        SdsTypeHeaderCandidate object_type;
        copy_words8(&object_type.kind_qualifiers, &result_type->kind_qualifiers);
        SdsNominalRecordCandidate *temporary = cxx_make_object_temporary(&object_type);
        SdsNodeCandidate *call_result = *result_slot;
        SdsNodeCandidate *temporary_symbol = make_variable_node((int)temporary);
        SdsNodeCandidate *destination = make_indirection(temporary_symbol);
        SdsNodeCandidate *assignment = make_assignment(51, destination, call_result);
        *result_slot = cxx_complete_temporary_initialization(temporary, assignment);
    }
}
