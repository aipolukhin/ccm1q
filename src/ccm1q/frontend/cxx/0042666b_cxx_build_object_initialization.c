/* 0042666b cxx_build_object_initialization (READ: IDA. Select a copy from a compatible single class-valued argument or build the selected constructor call.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments) __asm__("FUN_004149d0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f697");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f647");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **value_slot, int build_copy, _DWORD *ambiguous_out) __asm__("FUN_00427089");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **node_slot) __asm__("FUN_00414e8b");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type) __asm__("FUN_004156a5");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *table_slot, int slots) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");
extern int __cdecl set_derivation_at(int header, int entry, int kind, int payload) __asm__("FUN_0048587c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_00426824");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *destination_address, SdsNodeCandidate *source_expression) __asm__("FUN_00426e99");
SdsNodeCandidate *__cdecl cxx_build_object_initialization(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *destination_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_0042666b");

SdsNodeCandidate *__cdecl cxx_build_object_initialization(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *destination_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access)
{
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(object_type);
    if (cxx_argument_tree_count(arguments) != 1)
        return cxx_build_constructor_call(owner, destination_address, arguments, virtual_base_argument, check_access);

    SdsTypeHeaderCandidate argument_type;
    copy_words8((unsigned int *)&argument_type, (const unsigned int *)&arguments->type_header);
    if (!cxx_is_constructed_aggregate(&argument_type) ||
        struct_descriptor(&argument_type) != (SdsTypeDescriptorCandidate *)owner) {
        if (!is_struct_or_union_type(&argument_type) || cxx_find_copy_constructor(owner) ||
            convert_by_constructor(object_type, (_DWORD **)&arguments, 0, nullptr) ||
            (!cxx_convert_class_value(&argument_type, object_type, &arguments) &&
             !pointer_targets_compatible(&argument_type, object_type)))
            return cxx_build_constructor_call(owner, destination_address, arguments, virtual_base_argument, check_access);
    }

    /* Convert a compatible base subobject to a reference for the copy. */
    copy_words8((unsigned int *)&argument_type, (const unsigned int *)&arguments->type_header);
    if (struct_descriptor(&argument_type) != (SdsTypeDescriptorCandidate *)owner) {
        allocate_derivation_table((_DWORD *)&argument_type.derivation_table, 2);
        argument_type.kind_qualifiers = object_type->kind_qualifiers;
        argument_type.derivation_count = 1;
        argument_type.derivation_index = 0;
        set_derivation((int)&argument_type, 0, 8, 0);
        set_derivation_at((int)&argument_type, 1, 0, (int)owner);
        arguments = backend_convert_expression_type(arguments, &argument_type);
    }
    return cxx_copy_construct(destination_address, arguments);
}
