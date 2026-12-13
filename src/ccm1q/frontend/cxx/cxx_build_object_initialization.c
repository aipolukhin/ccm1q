/* Select a copy from a compatible single class-valued argument or build the selected constructor call. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_argument_tree_count(const SdsExpression *arguments);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type_header);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor);
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **value_slot, int build_copy, unsigned int *ambiguous_out);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **node_slot);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *table_slot, int slots);
extern int __cdecl set_derivation(int header, int entry, int kind, int payload);
extern int __cdecl set_derivation_at(int header, int entry, int kind, int payload);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *class_record, SdsExpression *object_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *destination_address, SdsExpression *source_expression);
SdsExpression *__cdecl cxx_build_object_initialization(SdsTypeHeader *object_type, SdsExpression *destination_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);

SdsExpression *__cdecl cxx_build_object_initialization(SdsTypeHeader *object_type, SdsExpression *destination_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access)
{
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(object_type);
    if (cxx_argument_tree_count(arguments) != 1)
        return cxx_build_constructor_call(owner, destination_address, arguments, virtual_base_argument, check_access);

    SdsTypeHeader argument_type;
    copy_words8((unsigned int *)&argument_type, (const unsigned int *)&arguments->type_header);
    if (!cxx_is_constructed_aggregate(&argument_type) ||
        struct_descriptor(&argument_type) != (SdsTypeDescriptor *)owner) {
        if (!is_struct_or_union_type(&argument_type) || cxx_find_copy_constructor(owner) ||
            convert_by_constructor(object_type, (unsigned int **)&arguments, 0, 0) ||
            (!cxx_convert_class_value(&argument_type, object_type, &arguments) &&
             !pointer_targets_compatible(&argument_type, object_type)))
            return cxx_build_constructor_call(owner, destination_address, arguments, virtual_base_argument, check_access);
    }

    /* Convert a compatible base subobject to a reference for the copy. */
    copy_words8((unsigned int *)&argument_type, (const unsigned int *)&arguments->type_header);
    if (struct_descriptor(&argument_type) != (SdsTypeDescriptor *)owner) {
        allocate_derivation_table((unsigned int *)&argument_type.derivation_table, 2);
        argument_type.kind_qualifiers = object_type->kind_qualifiers;
        argument_type.derivation_count = 1;
        argument_type.derivation_index = 0;
        set_derivation((int)&argument_type, 0, 8, 0);
        set_derivation_at((int)&argument_type, 1, 0, (int)owner);
        arguments = backend_convert_expression_type(arguments, &argument_type);
    }
    return cxx_copy_construct(destination_address, arguments);
}
