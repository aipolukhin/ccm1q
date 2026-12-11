/* 0045d3cd make_member_access (READ: IDA. Validate the member and object types, adjust for class inheritance, and build the field lvalue or method expression and object argument.) */
#include "ccm1q_raw.h"
extern char str_member_pointer_must_follow_op[] __asm__("s_member_pointer_must_follow_.*_op_004a8108");
extern char str_member_pointer_must_follow_o[] __asm__("s_member_pointer_must_follow_->*_o_004a8130");
extern char str_class_object_must_precede_ope[] __asm__("s_class_object_must_precede_.*_ope_004a8158");
extern char str_class_pointer_must_precede_o[] __asm__("s_class_pointer_must_precede_->*_o_004a8180");
extern char str_not_a_base_class_of[] __asm__("s_'%s'_not_a_base_class_of_'%s'_004a80a0");
extern SdsTypeHeaderCandidate signed_char_type_header __asm__("DAT_004b4b48");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int cxx_call_object __asm__("DAT_004bd6c4");

extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous, int *access) __asm__("FUN_0042f8bb");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_two_texts(char *format, int first, int second) __asm__("FUN_0048e2d0");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int path, int base_class) __asm__("FUN_0042bd75");
extern int __cdecl cxx_base_is_inaccessible(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base, int diagnose) __asm__("FUN_004019c5");
extern SdsNodeCandidate *__cdecl cxx_build_base_object_argument(SdsNodeCandidate *object_address, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record) __asm__("FUN_0045b677");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(SdsNodeCandidate *expression) __asm__("FUN_00421931");
extern int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");
extern SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence) __asm__("FUN_0045c910");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *address) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *object_expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *test, SdsNodeCandidate *true_value, SdsNodeCandidate *false_value) __asm__("FUN_004101bc");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsNominalRecordCandidate *symbol, SdsTypeHeaderCandidate *type_header, int flags) __asm__("FUN_0043e365");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int __cdecl make_tagged_type(int type_header, int class_record) __asm__("FUN_0045528d");
extern SdsNodeCandidate *__cdecl make_assignment(int opcode, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d010");

SdsNodeCandidate *__cdecl make_member_access(SdsNodeCandidate *object, SdsNodeCandidate *member_pointer, int through_pointer) __asm__("FUN_0045d3cd");

SdsNodeCandidate *__cdecl make_member_access(SdsNodeCandidate *object, SdsNodeCandidate *member_pointer, int through_pointer)
{
    SdsTypeHeaderCandidate member_pointer_type;
    copy_words8((unsigned int *)&member_pointer_type, (const unsigned int *)&member_pointer->type_header);
    if (!derivation_has_kind16(&member_pointer_type)) {
        ccm_raw_template_message(through_pointer ? str_member_pointer_must_follow_o : str_member_pointer_must_follow_op);
        return make_int_constant(0);
    }
    SdsNominalRecordCandidate *declaring_class =
        (SdsNominalRecordCandidate *)struct_descriptor(&member_pointer_type);
    SdsTypeHeaderCandidate member_type;
    ccm_header_base_step(&member_pointer_type, &member_type);

    SdsNodeCandidate *object_address = through_pointer ? object : cxx_member_address(object);
    const unsigned int object_kind = object_address->type_header.kind_qualifiers & 0x0f;
    if (!header_is_pointer(&object_address->type_header)
        || derivation_kind_at(&object_address->type_header, 1)
        || (object_kind != 10 && object_kind != 12)) {
        ccm_raw_template_message(through_pointer ? str_class_pointer_must_precede_o : str_class_object_must_precede_ope);
        return make_int_constant(0);
    }

    SdsTypeHeaderCandidate address_type;
    ccm_header_base_step(&object_address->type_header, &address_type);
    SdsNominalRecordCandidate *object_class = (SdsNominalRecordCandidate *)struct_descriptor(&address_type);
    if (declaring_class != object_class) {
        int ambiguous;
        int access;
        SdsNominalRecordCandidate *path =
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
    SdsNodeCandidate *address_to_save = nullptr;
    SdsNodeCandidate *address_temporary = nullptr;
    if (!(backend_opcode_class_flags[(signed char)object_address->opcode] & 0x10)) {
        const SdsNodeCandidate *child = (const SdsNodeCandidate *)object_address->value_or_left_1c;
        if (object_address->opcode != 19 || !(backend_opcode_class_flags[(signed char)child->opcode] & 0x10)) {
            address_to_save = object_address;
            address_temporary = make_temporary(&address_type);
            object_address = copy_expression_tree(address_temporary);
        }
    }

    SdsNodeCandidate *member_setup = nullptr;
    SdsNominalRecordCandidate *fixed_member;
    int fixed_displacement;
    int fixed_virtual_displacement;
    const int is_fixed = cxx_decode_constant_member_pointer(&member_pointer, declaring_class, &fixed_member,
                                          &fixed_displacement, &fixed_virtual_displacement);
    if (!is_fixed) {
        member_pointer = cxx_member_address(member_pointer);
        cxx_stabilize_member_pointer_address(member_pointer, &member_setup);
    }

    const int is_method = header_is_function(&member_type);
    SdsTypeHeaderCandidate *storage_type = is_method ? &cxx_member_function_pointer_virtual_base_type : &cxx_member_data_pointer_virtual_base_type;
    SdsNominalRecordCandidate **storage_fields = (SdsNominalRecordCandidate **)ccm_function_descriptor(storage_type);
    if (declaring_class->flags_08 & 0x4000000) {
        if (is_fixed) {
            if (fixed_virtual_displacement) {
                SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
                SdsNodeCandidate *offset_address = cxx_make_offset_argument_pair(copied_address, fixed_virtual_displacement - 1, &address_type);
                object_address = make_indirection(offset_address);
            }
        } else {
            /* The method representation starts with an address word before the deltas. */
            SdsNominalRecordCandidate *offset_field = (*storage_fields)->next;
            if (is_method)
                offset_field = offset_field->next;
            const unsigned int byte_offset = *(const unsigned int *)&offset_field->flags_04;
            SdsNodeCandidate *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsNodeCandidate *field_address = cxx_make_offset_argument_pair(member_address, byte_offset, sizeof_result_type);
            SdsNodeCandidate *virtual_displacement = make_indirection(field_address);
            SdsNodeCandidate *minus_one = make_typed_constant(-1u, sizeof_result_type);
            SdsNodeCandidate *field_copy = backend_copy_expression_node(virtual_displacement);
            SdsNodeCandidate *decoded_displacement = ccm1q_construct_72(field_copy, minus_one);
            SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
            SdsNodeCandidate *adjusted_address = ccm1q_construct_72(copied_address, decoded_displacement);
            SdsTypeHeaderCandidate indirect_type;
            make_pointer_type(&address_type, &indirect_type);
            SdsNodeCandidate *adjusted_copy = backend_copy_expression_node(adjusted_address);
            SdsNodeCandidate *typed_address = backend_convert_expression_type(adjusted_copy, &indirect_type);
            SdsNodeCandidate *adjusted_object = make_indirection(typed_address);
            object_address = make_conditional(virtual_displacement, adjusted_object, object_address);
        }
    }

    SdsNodeCandidate *result;
    if (is_method) {
        if (declaring_class->flags_08 & 0x6000000) {
            if (is_fixed) {
                if (fixed_displacement) {
                    SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
                    SdsNodeCandidate *offset_address = cxx_make_offset_argument_pair(copied_address, fixed_virtual_displacement - 1, &address_type);
                    object_address = make_indirection(offset_address);
                }
            } else {
                SdsNominalRecordCandidate **method_fields = (SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
                const unsigned int delta_offset = *(const unsigned int *)&(*method_fields)->next->flags_04;
                SdsNodeCandidate *member_address = cxx_copy_stable_object_expression(member_pointer);
                SdsNodeCandidate *delta_address = cxx_make_offset_argument_pair(member_address, delta_offset, sizeof_result_type);
                SdsNodeCandidate *this_delta = make_indirection(delta_address);
                SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
                object_address = ccm1q_construct_72(copied_address, this_delta);
            }
        }

        if (is_fixed) {
            result = make_symbol_value(fixed_member, &member_type, 0);
        } else {
            SdsNodeCandidate *lvalue = *node_allocate(&result);
            lvalue->opcode = 19;
            copy_words8((unsigned int *)&lvalue->type_header, (const unsigned int *)&member_type);
            SdsNodeCandidate *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsNodeCandidate *function_address = cxx_make_offset_argument_pair(member_address, 0, &member_pointer_type);
            result->value_or_left_1c = (unsigned int)make_indirection(function_address);
        }
        make_tagged_type((int)&member_type, (int)declaring_class);
        make_pointer_type(&member_type, &address_type);
        object_address = backend_convert_expression_type(object_address, &address_type);
        if (address_to_save) {
            SdsNodeCandidate *temporary_lvalue = copy_expression_tree(address_temporary);
            SdsNodeCandidate *save_address = make_assignment(51, temporary_lvalue, address_to_save);
            object_address = ccm1q_construct_49_50(49, save_address, object_address);
            address_to_save = nullptr;
        }
        cxx_call_object = (int)object_address;
    } else {
        SdsNodeCandidate *component_address;
        if (is_fixed) {
            SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
            component_address = cxx_make_offset_argument_pair(copied_address, fixed_displacement - 1, &member_type);
        } else {
            make_pointer_type(&member_type, &address_type);
            SdsNodeCandidate *minus_one = make_typed_constant(-1u, sizeof_result_type);
            SdsNodeCandidate *member_address = cxx_copy_stable_object_expression(member_pointer);
            SdsNodeCandidate *displacement_address = cxx_make_offset_argument_pair(member_address, 0, sizeof_result_type);
            SdsNodeCandidate *displacement = make_indirection(displacement_address);
            SdsNodeCandidate *decoded_displacement = ccm1q_construct_72(displacement, minus_one);
            SdsNodeCandidate *copied_address = copy_expression_tree(object_address);
            SdsNodeCandidate *adjusted_address = ccm1q_construct_72(copied_address, decoded_displacement);
            component_address = backend_convert_expression_type(adjusted_address, &address_type);
        }
        result = make_indirection(component_address);
    }

    if (address_to_save) {
        SdsNodeCandidate *temporary_lvalue = copy_expression_tree(address_temporary);
        SdsNodeCandidate *save_address = make_assignment(51, temporary_lvalue, address_to_save);
        result = ccm1q_construct_49_50(49, save_address, result);
    }
    if (member_setup)
        return ccm1q_construct_49_50(49, member_setup, result);
    return result;
}
