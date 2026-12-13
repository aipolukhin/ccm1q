/* Emit the destructor null-object return and vtable initializers, or retain the initializer expression during the scan pass. */
#include "compiler_abi.h"
extern SdsSymbol *cxx_current_class;
extern int current_block;
extern int home_frames_off;
extern SdsExpression *single_expression_record;
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern SdsExpression *__cdecl make_indirection(SdsExpression *expression);
extern int __cdecl make_logical_not(unsigned char *expression);
extern SdsExpression *__cdecl cxx_build_vtable_initializers(SdsSymbol *class_record, SdsExpression *object);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
extern int __cdecl bb_ebcc(ccm1q_expression_view *condition);
extern int bb_beg(void);
extern int __cdecl bb_eret(SdsExpression *return_value);
extern void __cdecl set_jump_target(int branch, int target);
extern SdsAction *__cdecl add_statement_expression(int statement_tree);
void cxx_begin_destructor_body(void);

void cxx_begin_destructor_body(void)
{
    SdsSymbol *this_symbol = cxx_this_symbol();
    SdsTypeHeader this_type;
    copy_words8((unsigned int *)&this_type, (const unsigned int *)&this_symbol->type_header);
    SdsExpression *this_value = make_indirection(make_variable_node((int)this_symbol));
    SdsExpression *is_null = (SdsExpression *)make_logical_not((unsigned char *)this_value);
    SdsExpression *vtable_target = make_indirection(make_variable_node((int)this_symbol));
    SdsExpression *vtable_initializers = cxx_build_vtable_initializers(cxx_current_class, vtable_target);
    if (home_frames_off) {
        if (vtable_initializers)
            append_expression_sequence(&single_expression_record, vtable_initializers);
        return;
    }

    /* A null object takes the empty return block before the vtable changes. */
    int not_null = make_logical_not((unsigned char *)is_null);
    int body_branch = bb_ebcc((ccm1q_expression_view *)not_null);
    bb_beg();
    bb_eret(0);
    bb_beg();
    set_jump_target(body_branch, current_block);
    if (vtable_initializers)
        add_statement_expression((int)vtable_initializers);
}
