/* Compare the code address and displacements of the pointer representation in the original order, stabilizing operands with side effects. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsTypeHeader *sizeof_result_type;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_symbol_node(SdsDerivationEntry *entry, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_typed_constant(unsigned int value, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(SdsExpression *expression);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *expression);
extern SdsExpression *__cdecl make_comparison_expression(int comparison, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_comma_expression(int operation, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl make_conditional(SdsExpression *condition, SdsExpression *when_true, SdsExpression *when_false);
SdsExpression *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsExpression *left, SdsExpression *right);

typedef struct {
    SdsExpression *value;
    SdsSymbol *method;
    int member_offset;
    int virtual_offset;
    int constant;
} MemberPointerComparisonOperand;

static void decode_comparison_operand(MemberPointerComparisonOperand *operand, SdsSymbol *owner, SdsExpression **sequence);
static SdsExpression *comparison_field(SdsExpression *address, unsigned int field_offset, SdsTypeHeader *field_type);
static SdsExpression *comparison_method(const MemberPointerComparisonOperand *operand, SdsTypeHeader *method_type, SdsTypeHeader *pointer_type);

SdsExpression *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsExpression *left, SdsExpression *right)
{
    SdsTypeHeader pointer_type, member_type;
    copy_words8((unsigned int *)&pointer_type, (const unsigned int *)&left->type_header);
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(&pointer_type);
    ccm_header_base_step(&pointer_type, &member_type);
    SdsExpression *sequence = 0;
    MemberPointerComparisonOperand lhs = {.value = left};
    MemberPointerComparisonOperand rhs = {.value = right};
    decode_comparison_operand(&lhs, owner, &sequence);
    decode_comparison_operand(&rhs, owner, &sequence);

    SdsExpression *method_comparison = 0;
    SdsSymbol **fields = (SdsSymbol **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    if (header_is_function(&member_type)) {
        SdsTypeHeader code_pointer_type;
        make_pointer_type(&member_type, &code_pointer_type);
        SdsExpression *right_code = comparison_method(&rhs, &member_type, &code_pointer_type);
        SdsExpression *left_code = comparison_method(&lhs, &member_type, &code_pointer_type);
        method_comparison = make_comparison_expression(comparison, left_code, right_code);
        if (sequence) {
            method_comparison = make_comma_expression(EXPR_COMMA, sequence, method_comparison);
            sequence = 0;
        }
        if (!(owner->flags & 0x6000000))
            return method_comparison;
        SdsSymbol *first_field = *(SdsSymbol **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        fields = &first_field->next;
    }

    SdsSymbol *field = *fields;
    unsigned int field_offset = field->payload;
    SdsExpression *right_field = rhs.constant
        ? make_typed_constant(rhs.member_offset, sizeof_result_type)
        : comparison_field(rhs.value, field_offset, sizeof_result_type);
    SdsExpression *left_field = lhs.constant
        ? make_typed_constant(lhs.member_offset, sizeof_result_type)
        : comparison_field(lhs.value, field_offset, sizeof_result_type);
    SdsExpression *offset_comparison = make_comparison_expression(comparison, left_field, right_field);
    if (sequence)
        offset_comparison = make_comma_expression(EXPR_COMMA, sequence, offset_comparison);

    /* Each successful component comparison supplies the true arm of the original conditional. */
    if (owner->flags & 0x4000000) {
        field = field->next;
        field_offset = field->payload;
        right_field = rhs.constant
            ? make_typed_constant(rhs.virtual_offset, sizeof_result_type)
            : comparison_field(rhs.value, field_offset, sizeof_result_type);
        left_field = lhs.constant
            ? make_typed_constant(lhs.virtual_offset, sizeof_result_type)
            : comparison_field(lhs.value, field_offset, sizeof_result_type);
        SdsExpression *virtual_comparison = make_comparison_expression(comparison, left_field, right_field);
        SdsExpression *one = make_int_constant(1);
        offset_comparison = make_conditional(offset_comparison, one, virtual_comparison);
    }
    if (method_comparison) {
        SdsExpression *one = make_int_constant(1);
        return make_conditional(method_comparison, one, offset_comparison);
    }
    return offset_comparison;
}

static void decode_comparison_operand(MemberPointerComparisonOperand *operand, SdsSymbol *owner, SdsExpression **sequence)
{
    operand->constant = cxx_decode_constant_member_pointer(&operand->value, owner, &operand->method,
                                          &operand->member_offset, &operand->virtual_offset);
    if (!operand->constant) {
        operand->value = cxx_member_address(operand->value);
        cxx_stabilize_member_pointer_address(operand->value, sequence);
    }
}

static SdsExpression *comparison_field(SdsExpression *address, unsigned int field_offset, SdsTypeHeader *field_type)
{
    SdsExpression *copy = cxx_copy_stable_object_expression(address);
    return make_indirection(cxx_make_offset_argument_pair(copy, field_offset, field_type));
}

static SdsExpression *comparison_method(const MemberPointerComparisonOperand *operand, SdsTypeHeader *method_type, SdsTypeHeader *pointer_type)
{
    if (!operand->constant)
        return comparison_field(operand->value, 0, pointer_type);
    if (operand->method)
        return make_symbol_node((SdsDerivationEntry *)operand->method, method_type);
    return make_typed_constant(0, pointer_type);
}
