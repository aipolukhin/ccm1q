/* Lower a member-pointer argument to a scalar field or a representation record and materialize wide constants in data space 2. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
extern SdsTypeHeader *sizeof_result_type;
extern SdsTypeHeader cxx_member_function_pointer_adjusted_type;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);
extern SdsExpression *__cdecl make_typed_constant(unsigned int value, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *source);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int ccm_new_internal_name_id(void);
extern int __cdecl new_valued_label_symbol(int label_value, int symbol_class);
extern unsigned char *__cdecl gensym(unsigned int label);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *entry, SdsTypeHeader *type_header, int flags);
extern void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeader *pointer_type, SdsSymbol *member, int member_offset, int virtual_offset);
SdsExpression *__cdecl cxx_member_pointer_argument(SdsExpression *expression, SdsTypeHeader *argument_type);

SdsExpression *__cdecl cxx_member_pointer_argument(SdsExpression *expression, SdsTypeHeader *argument_type)
{
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(argument_type);
    SdsTypeHeader member_type, lowered_type;
    ccm_header_base_step(argument_type, &member_type);
    SdsSymbol *member;
    int member_offset, virtual_offset;
    int constant = cxx_decode_constant_member_pointer(&expression, owner, &member, &member_offset, &virtual_offset);

    if (!header_is_function(&member_type)) {
        if (!(owner->flags & 0x4000000)) {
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
        if (!(owner->flags & 0x6000000)) {
            if (member) {
                expression = backend_copy_expression_node(expression);
                copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)&lowered_type);
                expression->value_or_left = (unsigned int)member;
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
    SdsTypeHeader *record_type = &cxx_member_data_pointer_virtual_base_type;
    if (header_is_function(&member_type))
        record_type = (owner->flags & 0x4000000) ? &cxx_member_function_pointer_virtual_base_type : &cxx_member_function_pointer_adjusted_type;
    copy_words8((unsigned int *)argument_type, (const unsigned int *)record_type);
    if (!constant) {
        expression = backend_copy_expression_node(expression);
        copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)argument_type);
        return expression;
    }

    int label = ccm_new_internal_name_id();
    SdsSymbol *data_label = (SdsSymbol *)new_valued_label_symbol(label, 8);
    data_label->flags = 9;
    char *label_text = (char *)gensym(*nominal_record_label_slot(data_label));
    unsigned int width = type_alignment(argument_type);
    add_data_space(2, 0, width, 0, label_text);
    cxx_emit_member_pointer_constant(2, &lowered_type, member, member_offset, virtual_offset);
    return make_symbol_value((SdsDerivationEntry *)data_label, argument_type, 0);
}
