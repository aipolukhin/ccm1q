/* 0043cc82 cxx_build_deleting_destructor (READ: IDA. Build the single-object destructor and deallocation expression, preserving the operand and its side effects.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl has_side_effects(int expression) __asm__("FUN_0040b7cf");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *expression) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree, _DWORD *result_flags_address) __asm__("FUN_00414c88");
extern int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");
extern int __cdecl effects_of(int effects_expression) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, char destructor_flags, BOOL call_existing_destructor, _DWORD *cleanup_flags) __asm__("FUN_0043c438");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040d010");
SdsNodeCandidate *__cdecl cxx_build_deleting_destructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address) __asm__("FUN_0043cc82");

SdsNodeCandidate *__cdecl cxx_build_deleting_destructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address)
{
    _DWORD cleanup_flags = 0;
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(object_type);
    SdsNodeCandidate *setup = nullptr;
    SdsNominalRecordCandidate *destructor = cxx_find_class_destructor(owner);
    SdsNodeCandidate *cleanup;
    if (destructor) {
        cxx_check_member_access(destructor, 0, owner, nullptr, 0, nullptr, 0);
        if (has_side_effects((int)object_address)) {
            SdsNodeCandidate *temporary = (SdsNodeCandidate *)make_temporary(&object_address->type_header);
            SdsNodeCandidate *target = copy_expression_tree((_DWORD *)temporary);
            setup = make_assignment(51, target, object_address);
            object_address = temporary;
        }
        SdsNodeCandidate *deleting_flags = make_int_constant(3);
        SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object_address);
        SdsNodeCandidate *call = cxx_build_implicit_object_call(destructor, receiver, deleting_flags, &cleanup_flags);
        cleanup = (SdsNodeCandidate *)effects_of(check_const_assignments((int)call));
    } else {
        cleanup = cxx_synthesize_destructor(owner, object_address, 3, 0, &cleanup_flags);
    }
    if (cleanup_flags && cleanup) {
        SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
        cleanup = backend_convert_expression_type(cleanup, &ccm1q_ref_004b4b40);
        cleanup = make_conditional((_BYTE *)object_address, cleanup, skip);
    }
    if (setup)
        return cleanup ? ccm1q_construct_49_50(49, setup, cleanup) : setup;
    return cleanup;
}
