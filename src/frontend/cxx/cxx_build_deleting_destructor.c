/* Build the single-object destructor and deallocation expression, preserving the operand and its side effects. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsTypeHeader void_type_header;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl has_side_effects(int expression);
extern int __cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *expression);
extern SdsExpression *__cdecl make_assignment(int operation, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern SdsExpression *__cdecl cxx_build_implicit_object_call(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree, unsigned int *result_flags_address);
extern int __cdecl check_const_assignments(int tree);
extern int __cdecl effects_of(int effects_expression);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *object_expression, char destructor_flags, int call_existing_destructor, unsigned int *cleanup_flags);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);
extern SdsExpression *__cdecl make_comma_expression(int operation, SdsExpression *left, SdsExpression *right);
SdsExpression *__cdecl cxx_build_deleting_destructor(SdsTypeHeader *object_type, SdsExpression *object_address);

SdsExpression *__cdecl cxx_build_deleting_destructor(SdsTypeHeader *object_type, SdsExpression *object_address)
{
    unsigned int cleanup_flags = 0;
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(object_type);
    SdsExpression *setup = 0;
    SdsSymbol *destructor = cxx_find_class_destructor(owner);
    SdsExpression *cleanup;
    if (destructor) {
        cxx_check_member_access(destructor, 0, owner, 0, 0, 0, 0);
        if (has_side_effects((int)object_address)) {
            SdsExpression *temporary = (SdsExpression *)make_temporary(&object_address->type_header);
            SdsExpression *target = copy_expression_tree((unsigned int *)temporary);
            setup = make_assignment(EXPR_ASSIGN, target, object_address);
            object_address = temporary;
        }
        SdsExpression *deleting_flags = make_int_constant(3);
        SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object_address);
        SdsExpression *call = cxx_build_implicit_object_call(destructor, receiver, deleting_flags, &cleanup_flags);
        cleanup = (SdsExpression *)effects_of(check_const_assignments((int)call));
    } else {
        cleanup = cxx_synthesize_destructor(owner, object_address, 3, 0, &cleanup_flags);
    }
    if (cleanup_flags && cleanup) {
        SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), &void_type_header);
        cleanup = backend_convert_expression_type(cleanup, &void_type_header);
        cleanup = make_conditional((unsigned char *)object_address, cleanup, skip);
    }
    if (setup)
        return cleanup ? make_comma_expression(EXPR_COMMA, setup, cleanup) : setup;
    return cleanup;
}
