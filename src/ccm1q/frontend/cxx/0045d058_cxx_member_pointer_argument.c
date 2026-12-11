/* 0045d058 cxx_member_pointer_argument (READ: IDA. Lower a member-pointer argument to a scalar field or a representation record and materialize wide constants in data space 2.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_adjusted_type __asm__("DAT_004a8080");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source) __asm__("FUN_00455323");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int ccm_new_internal_name_id(void) __asm__("FUN_004058a7");
extern int __cdecl new_valued_label_symbol(int label_value, int symbol_class) __asm__("FUN_00454e17");
extern _BYTE *__cdecl gensym(unsigned int label) __asm__("FUN_004057f5");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *entry, SdsTypeHeaderCandidate *type_header, int flags) __asm__("FUN_0043e365");
extern void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeaderCandidate *pointer_type, SdsNominalRecordCandidate *member, int member_offset, int virtual_offset) __asm__("FUN_0045e512");
SdsNodeCandidate *__cdecl cxx_member_pointer_argument(SdsNodeCandidate *expression, SdsTypeHeaderCandidate *argument_type) __asm__("FUN_0045d058");

SdsNodeCandidate *__cdecl cxx_member_pointer_argument(SdsNodeCandidate *expression, SdsTypeHeaderCandidate *argument_type)
{
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(argument_type);
    SdsTypeHeaderCandidate member_type, lowered_type;
    ccm_header_base_step(argument_type, &member_type);
    SdsNominalRecordCandidate *member;
    int member_offset, virtual_offset;
    int constant = cxx_decode_constant_member_pointer(&expression, owner, &member, &member_offset, &virtual_offset);

    if (!header_is_function(&member_type)) {
        if (!(owner->flags_08 & 0x4000000)) {
            if (constant) {
                expression = make_typed_constant(member_offset, sizeof_result_type);
            } else {
                expression = backend_copy_expression_node(expression);
                copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)sizeof_result_type);
            }
            copy_words8((unsigned int *)argument_type, (const unsigned int *)sizeof_result_type);
            return expression;
        }
    } else {
        make_pointer_type(&member_type, &lowered_type);
        if (!(owner->flags_08 & 0x6000000)) {
            if (member) {
                expression = backend_copy_expression_node(expression);
                copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)&lowered_type);
                expression->value_or_left_1c = (unsigned int)member;
            } else {
                if (!constant)
                    return expression;
                expression = make_typed_constant(member_offset, &lowered_type);
            }
            copy_words8((unsigned int *)argument_type, (const unsigned int *)&lowered_type);
            return expression;
        }
    }

    /* Wide representations pass a record or a reference to a constant in data space 2. */
    copy_words8((unsigned int *)&lowered_type, (const unsigned int *)argument_type);
    SdsTypeHeaderCandidate *record_type = &cxx_member_data_pointer_virtual_base_type;
    if (header_is_function(&member_type))
        record_type = (owner->flags_08 & 0x4000000) ? &cxx_member_function_pointer_virtual_base_type : &cxx_member_function_pointer_adjusted_type;
    copy_words8((unsigned int *)argument_type, (const unsigned int *)record_type);
    if (!constant) {
        expression = backend_copy_expression_node(expression);
        copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)argument_type);
        return expression;
    }

    int label = ccm_new_internal_name_id();
    SdsNominalRecordCandidate *data_label = (SdsNominalRecordCandidate *)new_valued_label_symbol(label, 8);
    data_label->flags_08 = 9;
    char *label_text = (char *)gensym(*nominal_record_label_slot(data_label));
    unsigned int width = type_alignment(argument_type);
    add_data_space(2, 0, width, 0, label_text);
    cxx_emit_member_pointer_constant(2, &lowered_type, member, member_offset, virtual_offset);
    return make_symbol_value((SdsDerivationEntryCandidate *)data_label, argument_type, 0);
}
