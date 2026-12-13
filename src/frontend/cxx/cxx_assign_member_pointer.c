/* Stabilize operand addresses and assign the code pointer, member displacement, and virtual-base displacement where present. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsTypeHeader *sizeof_result_type;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_symbol_node(SdsDerivationEntry *entry, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_typed_constant(unsigned int value, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(SdsExpression *expression);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *expression);
extern SdsExpression *__cdecl make_assignment(int operation, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_comma_expression(int operation, SdsExpression *left, SdsExpression *right);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
SdsExpression *__cdecl cxx_assign_member_pointer(SdsExpression *target, SdsExpression *value, SdsTypeHeader *target_type);

static SdsExpression *member_pointer_field(SdsExpression *address, unsigned int offset, SdsTypeHeader *type_header);

SdsExpression *__cdecl cxx_assign_member_pointer(SdsExpression *target, SdsExpression *value, SdsTypeHeader *target_type)
{
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(target_type);
    SdsTypeHeader member_type;
    ccm_header_base_step(target_type, &member_type);
    SdsExpression *address_setup = 0;
    SdsSymbol *member;
    int member_offset, virtual_offset;
    int constant = cxx_decode_constant_member_pointer(&value, owner, &member, &member_offset, &virtual_offset);
    if (!constant) {
        value = cxx_member_address(value);
        cxx_stabilize_member_pointer_address(value, &address_setup);
    }
    target = cxx_member_address(target);
    cxx_stabilize_member_pointer_address(target, &address_setup);

    SdsExpression *sequence = 0;
    SdsSymbol **fields = (SdsSymbol **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    if (header_is_function(&member_type)) {
        SdsTypeHeader code_pointer_type;
        make_pointer_type(&member_type, &code_pointer_type);
        SdsExpression *source_value;
        if (constant) {
            if (member)
                source_value = make_symbol_node((SdsDerivationEntry *)member, &member_type);
            else
                source_value = make_typed_constant(0, &code_pointer_type);
        } else {
            source_value = member_pointer_field(value, 0, &code_pointer_type);
        }
        SdsExpression *destination = member_pointer_field(target, 0, &code_pointer_type);
        sequence = make_assignment(EXPR_ASSIGN, destination, source_value);
        if (address_setup) {
            sequence = make_comma_expression(EXPR_COMMA, address_setup, sequence);
            address_setup = 0;
        }
        if (!(owner->flags & 0x6000000))
            return sequence;

        SdsSymbol *first_field = *(SdsSymbol **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        fields = &first_field->next;
    }

    /* The displacement fields follow the code pointer in the method representation. */
    SdsSymbol *field = *fields;
    unsigned int field_offset = field->payload;
    SdsExpression *source_value;
    if (constant)
        source_value = make_typed_constant(member_offset, sizeof_result_type);
    else
        source_value = member_pointer_field(value, field_offset, sizeof_result_type);
    SdsExpression *destination = member_pointer_field(target, field_offset, sizeof_result_type);
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, source_value);
    append_expression_sequence(&sequence, assignment);
    if (address_setup)
        sequence = make_comma_expression(EXPR_COMMA, address_setup, sequence);

    if (!(owner->flags & 0x4000000))
        return sequence;
    field = field->next;
    field_offset = field->payload;
    destination = member_pointer_field(target, field_offset, sizeof_result_type);
    if (constant)
        source_value = make_typed_constant(virtual_offset, sizeof_result_type);
    else
        source_value = member_pointer_field(value, field_offset, sizeof_result_type);
    assignment = make_assignment(EXPR_ASSIGN, destination, source_value);
    return make_comma_expression(EXPR_COMMA, sequence, assignment);
}

static SdsExpression *member_pointer_field(SdsExpression *address, unsigned int offset, SdsTypeHeader *type_header)
{
    SdsExpression *copy = cxx_copy_stable_object_expression(address);
    return make_indirection(cxx_make_offset_argument_pair(copy, offset, type_header));
}
