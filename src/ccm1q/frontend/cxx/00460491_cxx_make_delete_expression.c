/* 00460491 cxx_make_delete_expression (READ: IDA. Qualify the delete operand and select plain operator delete, a deleting destructor or array destruction.) */
#include "ccm1q_raw.h"
extern int cxx_suppress_lifetime_inlining __asm__("DAT_004bd4c0");
extern char str_operand_for_delete_must_be_poi[] __asm__("s_operand_for_'delete'_must_be_poi_004a85fc");
extern char str_array_must_be_deleted_using_s[] __asm__("s_array_must_be_deleted_using_[]_s_004a8624");
extern char str_pointer_to_const_cannot_be_delet[] __asm__("s_pointer_to_const_cannot_be_delet_004a864c");
extern char str_cxxdelx[] __asm__("s_cxxdelx_004a8670");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043a8b0");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f647");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl cxx_call_operator_delete(SdsNodeCandidate *node, SdsNominalRecordCandidate *descriptor) __asm__("FUN_004608a2");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl cxx_build_vector_destructor(_DWORD *object_expression, SdsTypeHeaderCandidate *type_header, int destructor_flags) __asm__("FUN_0043c9cb");
extern SdsNodeCandidate *__cdecl cxx_build_deleting_destructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address) __asm__("FUN_0043cc82");
SdsNodeCandidate *__cdecl cxx_make_delete_expression(SdsNodeCandidate *operand, int global_scope, int array_delete) __asm__("FUN_00460491");

SdsNodeCandidate *__cdecl cxx_make_delete_expression(SdsNodeCandidate *operand, int global_scope, int array_delete)
{
    if (!header_is_pointer(&operand->type_header)) {
        ccm_raw_template_message(str_operand_for_delete_must_be_poi);
        return make_int_constant(0);
    }

    SdsTypeHeaderCandidate object_type;
    ccm_header_base_step(&operand->type_header, &object_type);
    if (type_base_code_is_768(&object_type) && !array_delete) {
        ccm_raw_template_message(str_array_must_be_deleted_using_s);
        array_delete = 1;
    }
    if (ccm_qualifier_test(&object_type, 0x40, 1))
        ccm_raw_template_message(str_pointer_to_const_cannot_be_delet);

    if (!cxx_type_needs_destruction(&object_type)) {
        SdsNominalRecordCandidate *owner = nullptr;
        if (!global_scope && !array_delete && is_struct_or_union_type(&object_type))
            owner = (SdsNominalRecordCandidate *)struct_descriptor(&object_type);
        return cxx_call_operator_delete(operand, owner);
    }

    if (ccm_qualifier_test(&object_type, 0xc0, 3)) {
        SdsTypeHeaderCandidate pointer_type;
        clear_qualifiers(&object_type, (char)0xc0, 3);
        make_pointer_type(&object_type, &pointer_type);
        operand = backend_convert_expression_type(operand, &pointer_type);
    }
    if (array_delete) {
        while (header_is_pointer(&object_type))
            ccm_header_base_step(&object_type, &object_type);
        SdsNodeCandidate *cleanup = (SdsNodeCandidate *)cxx_build_vector_destructor((_DWORD *)operand, &object_type, 1);
        if (!cleanup)
            ccm_template_error(str_cxxdelx);
        return cleanup;
    }

    cxx_suppress_lifetime_inlining = 1;
    SdsNodeCandidate *cleanup = cxx_build_deleting_destructor(&object_type, operand);
    cxx_suppress_lifetime_inlining = 0;
    return cleanup;
}
