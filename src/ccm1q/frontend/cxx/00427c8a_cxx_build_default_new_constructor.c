/* 00427c8a cxx_build_default_new_constructor (READ: IDA. Build the accessible default constructor call for the allocated object, or synthesize the initialization of its subobjects.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree) __asm__("FUN_00414a34");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree) __asm__("FUN_00414c62");
extern int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");
extern int __cdecl effects_of(int effects_expression) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, int constructor_mode) __asm__("FUN_00427d8e");
SdsNodeCandidate *__cdecl cxx_build_default_new_constructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address) __asm__("FUN_00427c8a");

SdsNodeCandidate *__cdecl cxx_build_default_new_constructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address)
{
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(object_type);
    SdsNominalRecordCandidate *constructor = first_constructor_record(owner);
    if (!constructor) {
        if (object_address->opcode == 8)
            object_address = nullptr;
        return cxx_synthesize_default_constructor(owner, object_address, 0);
    }

    cxx_check_member_access(constructor, 0, owner, nullptr, 0, nullptr, 0);
    SdsNodeCandidate *arguments = nullptr;
    if (cxx_has_virtual_base(owner)) {
        SdsNodeCandidate *virtual_base_flags = make_int_constant(0);
        arguments = cxx_prepend_call_argument((unsigned int)virtual_base_flags, 0);
    }
    SdsNodeCandidate *call = cxx_call_with_implicit_object(constructor, object_address, arguments);
    return (SdsNodeCandidate *)effects_of(check_const_assignments((int)call));
}
