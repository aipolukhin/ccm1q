/* Build the accessible default constructor call for the allocated object, or synthesize the initialization of its subobjects. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree);
extern SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree);
extern int __cdecl check_const_assignments(int tree);
extern int __cdecl effects_of(int effects_expression);
extern SdsExpression *__cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *object_expression, int constructor_mode);
SdsExpression *__cdecl cxx_build_default_new_constructor(SdsTypeHeader *object_type, SdsExpression *object_address);

SdsExpression *__cdecl cxx_build_default_new_constructor(SdsTypeHeader *object_type, SdsExpression *object_address)
{
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(object_type);
    SdsSymbol *constructor = first_constructor_record(owner);
    if (!constructor) {
        if (object_address->opcode == EXPR_CONSTANT)
            object_address = 0;
        return cxx_synthesize_default_constructor(owner, object_address, 0);
    }

    cxx_check_member_access(constructor, 0, owner, 0, 0, 0, 0);
    SdsExpression *arguments = 0;
    if (cxx_has_virtual_base(owner)) {
        SdsExpression *virtual_base_flags = make_int_constant(0);
        arguments = cxx_prepend_call_argument((unsigned int)virtual_base_flags, 0);
    }
    SdsExpression *call = cxx_call_with_implicit_object(constructor, object_address, arguments);
    return (SdsExpression *)effects_of(check_const_assignments((int)call));
}
