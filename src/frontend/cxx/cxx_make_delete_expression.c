/* Qualify the delete operand and select plain operator delete, a deleting destructor or array destruction. */
#include "compiler_abi.h"
extern int cxx_suppress_lifetime_inlining;
extern char str_operand_for_delete_must_be_poi[];
extern char str_array_must_be_deleted_using_s[];
extern char str_pointer_to_const_cannot_be_delet[];
extern char str_cxxdelx[];
extern int header_is_pointer(SdsTypeHeader *type_header);
extern void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int base_type_is_array(SdsTypeHeader *type_header);
extern int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern char ccm_raw_template_message(char *message);
extern char ccm_template_error(char *message) __attribute__((noreturn));
extern SdsExpression *make_int_constant(unsigned int value);
extern int cxx_type_needs_destruction(SdsTypeHeader *type_header);
extern int is_struct_or_union_type(const SdsTypeHeader *type_header);
extern SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *cxx_call_operator_delete(SdsExpression *node, SdsSymbol *descriptor);
extern SdsTypeHeader *clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int cxx_build_vector_destructor(unsigned int *object_expression, SdsTypeHeader *type_header, int destructor_flags);
extern SdsExpression *cxx_build_deleting_destructor(SdsTypeHeader *object_type, SdsExpression *object_address);
SdsExpression *cxx_make_delete_expression(SdsExpression *operand, int global_scope, int array_delete)
{
    if (!header_is_pointer(&operand->type_header)) {
        ccm_raw_template_message(str_operand_for_delete_must_be_poi);
        return make_int_constant(0);
    }

    SdsTypeHeader object_type;
    ccm_header_base_step(&operand->type_header, &object_type);
    if (base_type_is_array(&object_type) && !array_delete) {
        ccm_raw_template_message(str_array_must_be_deleted_using_s);
        array_delete = 1;
    }
    if (ccm_qualifier_test(&object_type, 0x40, 1))
        ccm_raw_template_message(str_pointer_to_const_cannot_be_delet);

    if (!cxx_type_needs_destruction(&object_type)) {
        SdsSymbol *owner = 0;
        if (!global_scope && !array_delete && is_struct_or_union_type(&object_type))
            owner = (SdsSymbol *)struct_descriptor(&object_type);
        return cxx_call_operator_delete(operand, owner);
    }

    if (ccm_qualifier_test(&object_type, 0xc0, 3)) {
        SdsTypeHeader pointer_type;
        clear_qualifiers(&object_type, (char)0xc0, 3);
        make_pointer_type(&object_type, &pointer_type);
        operand = backend_convert_expression_type(operand, &pointer_type);
    }
    if (array_delete) {
        while (header_is_pointer(&object_type))
            ccm_header_base_step(&object_type, &object_type);
        SdsExpression *cleanup = (SdsExpression *)cxx_build_vector_destructor((unsigned int *)operand, &object_type, 1);
        if (!cleanup)
            ccm_template_error(str_cxxdelx);
        return cleanup;
    }

    cxx_suppress_lifetime_inlining = 1;
    SdsExpression *cleanup = cxx_build_deleting_destructor(&object_type, operand);
    cxx_suppress_lifetime_inlining = 0;
    return cleanup;
}
