/* 0043aef7 cxx_begin_destructor_body (READ: IDA. Emit the destructor null-object return and vtable initializers, or retain the initializer expression during the scan pass.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int current_block __asm__("DAT_004bd66c");
extern int home_frames_off __asm__("DAT_004be754");
extern SdsNodeCandidate *single_expression_record __asm__("DAT_004be7e4");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *expression) __asm__("FUN_0048b806");
extern int __cdecl make_logical_not(_BYTE *expression) __asm__("FUN_0048b62d");
extern SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object) __asm__("FUN_0048cfb8");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
extern int __cdecl bb_ebcc(ccm1q_node_candidate *condition) __asm__("FUN_00408da0");
extern int bb_beg(void) __asm__("FUN_00407a5a");
extern int __cdecl bb_eret(SdsNodeCandidate *return_value) __asm__("FUN_00409125");
extern void __cdecl set_jump_target(int branch, int target) __asm__("FUN_00409767");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int statement_tree) __asm__("FUN_00407ddb");
void cxx_begin_destructor_body(void) __asm__("FUN_0043aef7");

void cxx_begin_destructor_body(void)
{
    SdsNominalRecordCandidate *this_symbol = cxx_this_symbol();
    SdsTypeHeaderCandidate this_type;
    copy_words8((unsigned int *)&this_type, (const unsigned int *)&this_symbol->type_header_18);
    SdsNodeCandidate *this_value = make_indirection(make_variable_node((int)this_symbol));
    SdsNodeCandidate *is_null = (SdsNodeCandidate *)make_logical_not((_BYTE *)this_value);
    SdsNodeCandidate *vtable_target = make_indirection(make_variable_node((int)this_symbol));
    SdsNodeCandidate *vtable_initializers = cxx_build_vtable_initializers(cxx_current_class, vtable_target);
    if (home_frames_off) {
        if (vtable_initializers)
            append_expression_sequence(&single_expression_record, vtable_initializers);
        return;
    }

    /* A null object takes the empty return block before the vtable changes. */
    int not_null = make_logical_not((_BYTE *)is_null);
    int body_branch = bb_ebcc((ccm1q_node_candidate *)not_null);
    bb_beg();
    bb_eret(nullptr);
    bb_beg();
    set_jump_target(body_branch, current_block);
    if (vtable_initializers)
        add_statement_expression((int)vtable_initializers);
}
