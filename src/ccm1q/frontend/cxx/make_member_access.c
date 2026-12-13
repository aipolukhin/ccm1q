/* Validate the member and object types, adjust for class inheritance, and build the field lvalue or method expression and object argument. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern char str_member_pointer_must_follow_op[];
extern char str_member_pointer_must_follow_o[];
extern char str_class_object_must_precede_ope[];
extern char str_class_pointer_must_precede_o[];
extern char str_not_a_base_class_of[];
extern SdsTypeHeader signed_char_type_header;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeHeader *sizeof_result_type;
extern int cxx_call_object;

extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern char __cdecl ccm_raw_template_message(char *message);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous, int *access);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_two_texts(char *format, int first, int second);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int path, int base_class);
extern int __cdecl cxx_base_is_inaccessible(SdsSymbol *derived_class, SdsSymbol *base, int diagnose);
extern SdsExpression *__cdecl cxx_build_base_object_argument(SdsExpression *object_address, SdsSymbol *derived_class, SdsSymbol *base_record);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(SdsExpression *expression);
extern int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);
extern SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *address);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(SdsExpression *object_expression);
extern SdsExpression *__cdecl make_typed_constant(unsigned int value, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *source);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern SdsExpression *__cdecl make_conditional(SdsExpression *test, SdsExpression *true_value, SdsExpression *false_value);
extern SdsExpression *__cdecl make_symbol_value(SdsSymbol *symbol, SdsTypeHeader *type_header, int flags);
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int __cdecl make_tagged_type(int type_header, int class_record);
extern SdsExpression *__cdecl make_assignment(int opcode, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_comma_expression(int opcode, SdsExpression *first, SdsExpression *second);

SdsExpression *__cdecl make_member_access(SdsExpression *object, SdsExpression *member_pointer, int through_pointer);

SdsExpression *__cdecl make_member_access(SdsExpression *object, SdsExpression *member_pointer, int through_pointer)
{
    SdsTypeHeader member_pointer_type;
    copy_words8((unsigned int *)&member_pointer_type, (const unsigned int *)&member_pointer->type_header);
    if (!derivation_has_kind16(&member_pointer_type)) {
        ccm_raw_template_message(through_pointer ? str_member_pointer_must_follow_o : str_member_pointer_must_follow_op);
        return make_int_constant(0);
    }
    SdsSymbol *declaring_class =
        (SdsSymbol *)struct_descriptor(&member_pointer_type);
    SdsTypeHeader member_type;
    ccm_header_base_step(&member_pointer_type, &member_type);

    SdsExpression *object_address = through_pointer ? object : cxx_member_address(object);
    const unsigned int object_kind = object_address->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    if (!header_is_pointer(&object_address->type_header)
        || derivation_kind_at(&object_address->type_header, 1)
        || (object_kind != 10 && object_kind != 12)) {
        ccm_raw_template_message(through_pointer ? str_class_pointer_must_precede_o : str_class_object_must_precede_ope);
        return make_int_constant(0);
    }

    SdsTypeHeader address_type;
    ccm_header_base_step(&object_address->type_header, &address_type);
    SdsSymbol *object_class = (SdsSymbol *)struct_descriptor(&address_type);
    if (declaring_class != object_class) {
        int ambiguous;
        int access;
        SdsSymbol *path =
            cxx_resolve_accessible_base_path((int)declaring_class, object_class, &ambiguous, &access);
        if (!path) {
            const char *object_name = cxx_class_name_text(object_class);
            const char *owner_name = cxx_class_name_text(declaring_class);
            report_error_with_two_texts(str_not_a_base_class_of, (int)owner_name, (int)object_name);
            return make_int_constant(0);
        }
        if (ambiguous)
            cxx_report_ambiguous_lookup((int)object_class, (int)path, (int)declaring_class);
        if (access)
            cxx_base_is_inaccessible(object_class, path, 1);
        object_address = cxx_build_base_object_argument(object_address, object_class, path);
    }

    make_pointer_type(&signed_char_type_header, &address_type);
    object_address = backend_convert_expression_type(object_address, &address_type);
    SdsExpression *address_to_save = 0;
    SdsExpression *address_temporary = 0;
    if (!(backend_opcode_class_flags[(signed char)object_address->opcode] & EXPR_CLASS_LEAF)) {
        const SdsExpression *child = (const SdsExpression *)object_address->value_or_left;
        if (object_address->opcode != EXPR_INDIRECTION || !(backend_opcode_class_flags[(signed char)child->opcode] & EXPR_CLASS_LEAF)) {
            address_to_save = object_address;
            address_temporary = make_temporary(&address_type);
            object_address = copy_expression_tree(address_temporary);
        }
    }

    SdsExpression *member_setup = 0;
    SdsSymbol *fixed_member;
    int fixed_displacement;
    int fixed_virtual_displacement;
    const int is_fixed = cxx_decode_constant_member_pointer(&member_pointer, declaring_class, &fixed_member,
                                          &fixed_displacement, &fixed_virtual_displacement);
    if (!is_fixed) {
        member_pointer = cxx_member_address(member_pointer);
        cxx_stabilize_member_pointer_address(member_pointer, &member_setup);
    }

    const int is_method = header_is_function(&member_type);
    SdsTypeHeader *storage_type = is_method ? &cxx_member_function_pointer_virtual_base_type : &cxx_member_data_pointer_virtual_base_type;
    SdsSymbol **storage_fields = (SdsSymbol **)ccm_function_descriptor(storage_type);
    if (declaring_class->flags & 0x4000000) {
        if (is_fixed) {
            if (fixed_virtual_displacement) {
                SdsExpression *copied_address = copy_expression_tree(object_address);
                SdsExpression *offset_address = cxx_make_offset_argument_pair(copied_address, fixed_virtual_displacement - 1, &address_type);
                object_address = make_indirection(offset_address);
            }
        } else {
            /* The method representation starts with an address word before the deltas. */
            SdsSymbol *offset_field = (*storage_fields)->next;
            if (is_method)
                offset_field = offset_field->next;
            const unsigned int byte_offset = offset_field->payload;
            SdsExpression *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsExpression *field_address = cxx_make_offset_argument_pair(member_address, byte_offset, sizeof_result_type);
            SdsExpression *virtual_displacement = make_indirection(field_address);
            SdsExpression *minus_one = make_typed_constant(-1u, sizeof_result_type);
            SdsExpression *field_copy = backend_copy_expression_node(virtual_displacement);
            SdsExpression *decoded_displacement = make_addition_expression(field_copy, minus_one);
            SdsExpression *copied_address = copy_expression_tree(object_address);
            SdsExpression *adjusted_address = make_addition_expression(copied_address, decoded_displacement);
            SdsTypeHeader indirect_type;
            make_pointer_type(&address_type, &indirect_type);
            SdsExpression *adjusted_copy = backend_copy_expression_node(adjusted_address);
            SdsExpression *typed_address = backend_convert_expression_type(adjusted_copy, &indirect_type);
            SdsExpression *adjusted_object = make_indirection(typed_address);
            object_address = make_conditional(virtual_displacement, adjusted_object, object_address);
        }
    }

    SdsExpression *result;
    if (is_method) {
        if (declaring_class->flags & 0x6000000) {
            if (is_fixed) {
                if (fixed_displacement) {
                    SdsExpression *copied_address = copy_expression_tree(object_address);
                    SdsExpression *offset_address = cxx_make_offset_argument_pair(copied_address, fixed_virtual_displacement - 1, &address_type);
                    object_address = make_indirection(offset_address);
                }
            } else {
                SdsSymbol **method_fields = (SdsSymbol **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
                const unsigned int delta_offset = (*method_fields)->next->payload;
                SdsExpression *member_address = cxx_copy_stable_object_expression(member_pointer);
                SdsExpression *delta_address = cxx_make_offset_argument_pair(member_address, delta_offset, sizeof_result_type);
                SdsExpression *this_delta = make_indirection(delta_address);
                SdsExpression *copied_address = copy_expression_tree(object_address);
                object_address = make_addition_expression(copied_address, this_delta);
            }
        }

        if (is_fixed) {
            result = make_symbol_value(fixed_member, &member_type, 0);
        } else {
            SdsExpression *lvalue = *node_allocate(&result);
            lvalue->opcode = EXPR_INDIRECTION;
            copy_words8((unsigned int *)&lvalue->type_header, (const unsigned int *)&member_type);
            SdsExpression *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsExpression *function_address = cxx_make_offset_argument_pair(member_address, 0, &member_pointer_type);
            result->value_or_left = (unsigned int)make_indirection(function_address);
        }
        make_tagged_type((int)&member_type, (int)declaring_class);
        make_pointer_type(&member_type, &address_type);
        object_address = backend_convert_expression_type(object_address, &address_type);
        if (address_to_save) {
            SdsExpression *temporary_lvalue = copy_expression_tree(address_temporary);
            SdsExpression *save_address = make_assignment(EXPR_ASSIGN, temporary_lvalue, address_to_save);
            object_address = make_comma_expression(EXPR_COMMA, save_address, object_address);
            address_to_save = 0;
        }
        cxx_call_object = (int)object_address;
    } else {
        SdsExpression *component_address;
        if (is_fixed) {
            SdsExpression *copied_address = copy_expression_tree(object_address);
            component_address = cxx_make_offset_argument_pair(copied_address, fixed_displacement - 1, &member_type);
        } else {
            make_pointer_type(&member_type, &address_type);
            SdsExpression *minus_one = make_typed_constant(-1u, sizeof_result_type);
            SdsExpression *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsExpression *displacement_address = cxx_make_offset_argument_pair(member_address, 0, sizeof_result_type);
            SdsExpression *displacement = make_indirection(displacement_address);
            SdsExpression *decoded_displacement = make_addition_expression(displacement, minus_one);
            SdsExpression *copied_address = copy_expression_tree(object_address);
            SdsExpression *adjusted_address = make_addition_expression(copied_address, decoded_displacement);
            component_address = backend_convert_expression_type(adjusted_address, &address_type);
        }
        result = make_indirection(component_address);
    }

    if (address_to_save) {
        SdsExpression *temporary_lvalue = copy_expression_tree(address_temporary);
        SdsExpression *save_address = make_assignment(EXPR_ASSIGN, temporary_lvalue, address_to_save);
        result = make_comma_expression(EXPR_COMMA, save_address, result);
    }
    if (member_setup)
        return make_comma_expression(EXPR_COMMA, member_setup, result);
    return result;
}
