/* 0045c48a cxx_build_member_pointer_comparison (READ: IDA. Compare the code address and displacements of the pointer representation in the original order, stabilizing operands with side effects.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence) __asm__("FUN_0045c910");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNodeCandidate *__cdecl make_symbol_node(SdsDerivationEntryCandidate *entry, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004554f0");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *expression) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl ccm1q_construct_86_91(int comparison, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040dc5e");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *condition, SdsNodeCandidate *when_true, SdsNodeCandidate *when_false) __asm__("FUN_004101bc");
SdsNodeCandidate *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0045c48a");

typedef struct {
    SdsNodeCandidate *value;
    SdsNominalRecordCandidate *method;
    int member_offset;
    int virtual_offset;
    int constant;
} MemberPointerComparisonOperand;

static void decode_comparison_operand(MemberPointerComparisonOperand *operand, SdsNominalRecordCandidate *owner, SdsNodeCandidate **sequence);
static SdsNodeCandidate *comparison_field(SdsNodeCandidate *address, unsigned int field_offset, SdsTypeHeaderCandidate *field_type);
static SdsNodeCandidate *comparison_method(const MemberPointerComparisonOperand *operand, SdsTypeHeaderCandidate *method_type, SdsTypeHeaderCandidate *pointer_type);

SdsNodeCandidate *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsNodeCandidate *left, SdsNodeCandidate *right)
{
    SdsTypeHeaderCandidate pointer_type, member_type;
    copy_words8((unsigned int *)&pointer_type, (const unsigned int *)&left->type_header);
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(&pointer_type);
    ccm_header_base_step(&pointer_type, &member_type);
    SdsNodeCandidate *sequence = nullptr;
    MemberPointerComparisonOperand lhs = {.value = left};
    MemberPointerComparisonOperand rhs = {.value = right};
    decode_comparison_operand(&lhs, owner, &sequence);
    decode_comparison_operand(&rhs, owner, &sequence);

    SdsNodeCandidate *method_comparison = nullptr;
    SdsNominalRecordCandidate **fields = (SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    if (header_is_function(&member_type)) {
        SdsTypeHeaderCandidate code_pointer_type;
        make_pointer_type(&member_type, &code_pointer_type);
        SdsNodeCandidate *right_code = comparison_method(&rhs, &member_type, &code_pointer_type);
        SdsNodeCandidate *left_code = comparison_method(&lhs, &member_type, &code_pointer_type);
        method_comparison = ccm1q_construct_86_91(comparison, left_code, right_code);
        if (sequence) {
            method_comparison = ccm1q_construct_49_50(49, sequence, method_comparison);
            sequence = nullptr;
        }
        if (!(owner->flags_08 & 0x6000000))
            return method_comparison;
        SdsNominalRecordCandidate *first_field = *(SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        fields = &first_field->next;
    }

    SdsNominalRecordCandidate *field = *fields;
    unsigned int field_offset = *(_DWORD *)&field->flags_04;
    SdsNodeCandidate *right_field = rhs.constant
        ? make_typed_constant(rhs.member_offset, sizeof_result_type)
        : comparison_field(rhs.value, field_offset, sizeof_result_type);
    SdsNodeCandidate *left_field = lhs.constant
        ? make_typed_constant(lhs.member_offset, sizeof_result_type)
        : comparison_field(lhs.value, field_offset, sizeof_result_type);
    SdsNodeCandidate *offset_comparison = ccm1q_construct_86_91(comparison, left_field, right_field);
    if (sequence)
        offset_comparison = ccm1q_construct_49_50(49, sequence, offset_comparison);

    /* Each successful component comparison supplies the true arm of the original conditional. */
    if (owner->flags_08 & 0x4000000) {
        field = field->next;
        field_offset = *(_DWORD *)&field->flags_04;
        right_field = rhs.constant
            ? make_typed_constant(rhs.virtual_offset, sizeof_result_type)
            : comparison_field(rhs.value, field_offset, sizeof_result_type);
        left_field = lhs.constant
            ? make_typed_constant(lhs.virtual_offset, sizeof_result_type)
            : comparison_field(lhs.value, field_offset, sizeof_result_type);
        SdsNodeCandidate *virtual_comparison = ccm1q_construct_86_91(comparison, left_field, right_field);
        SdsNodeCandidate *one = make_int_constant(1);
        offset_comparison = make_conditional(offset_comparison, one, virtual_comparison);
    }
    if (method_comparison) {
        SdsNodeCandidate *one = make_int_constant(1);
        return make_conditional(method_comparison, one, offset_comparison);
    }
    return offset_comparison;
}

static void decode_comparison_operand(MemberPointerComparisonOperand *operand, SdsNominalRecordCandidate *owner, SdsNodeCandidate **sequence)
{
    operand->constant = cxx_decode_constant_member_pointer(&operand->value, owner, &operand->method,
                                          &operand->member_offset, &operand->virtual_offset);
    if (!operand->constant) {
        operand->value = cxx_member_address(operand->value);
        cxx_stabilize_member_pointer_address(operand->value, sequence);
    }
}

static SdsNodeCandidate *comparison_field(SdsNodeCandidate *address, unsigned int field_offset, SdsTypeHeaderCandidate *field_type)
{
    SdsNodeCandidate *copy = cxx_copy_stable_object_expression(address);
    return make_indirection(cxx_make_offset_argument_pair(copy, field_offset, field_type));
}

static SdsNodeCandidate *comparison_method(const MemberPointerComparisonOperand *operand, SdsTypeHeaderCandidate *method_type, SdsTypeHeaderCandidate *pointer_type)
{
    if (!operand->constant)
        return comparison_field(operand->value, 0, pointer_type);
    if (operand->method)
        return make_symbol_node((SdsDerivationEntryCandidate *)operand->method, method_type);
    return make_typed_constant(0, pointer_type);
}
