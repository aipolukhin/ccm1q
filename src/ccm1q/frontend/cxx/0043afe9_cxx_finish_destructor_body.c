/* 0043afe9 cxx_finish_destructor_body (READ: IDA. Destroy members and base subobjects in reverse order, then conditionally call operator delete in the ordinary pass.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int home_frames_off __asm__("DAT_004be754");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsNodeCandidate *single_expression_record __asm__("DAT_004be7e4");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *operand) __asm__("FUN_0048b806");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *left, const char *right) __asm__("_strcmp");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern int __cdecl cxx_build_subobject_destructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *member_record, SdsNominalRecordCandidate *base_record, int destructor_flags, int cleanup_flags, int call_existing_destructor) __asm__("FUN_0043c84f");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_83_85(int operation, SdsTypeHeaderCandidate *left, SdsTypeHeaderCandidate *right) __asm__("FUN_0040d0f4");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043a8b0");
extern SdsNodeCandidate *__cdecl cxx_call_operator_delete(SdsNodeCandidate *node, SdsNominalRecordCandidate *descriptor) __asm__("FUN_004608a2");
extern void __cdecl add_or_note_expression(int statement_tree) __asm__("FUN_0042bf31");
void cxx_finish_destructor_body(void) __asm__("FUN_0043afe9");

static SdsNodeCandidate *reverse_destruction_sequence(SdsNameListBlock *head);
static SdsNodeCandidate *destructor_flag_condition(SdsNominalRecordCandidate *hidden_flags, unsigned int mask);
static SdsNameListBlock *queue_virtual_base_destructors(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *object, int *cleanup_flags);

void cxx_finish_destructor_body(void)
{
    int cleanup_flags = 0;
    SdsNominalRecordCandidate *this_symbol = cxx_this_symbol();
    SdsNodeCandidate *object = make_indirection(make_variable_node((int)this_symbol));
    SdsNameListBlock *destructors = queue_virtual_base_destructors(this_symbol, object, &cleanup_flags);

    for (SdsNominalRecordCandidate *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base)) {
        if (base->flags_08 & 0x2000000)
            continue;
        SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object);
        int call = cxx_build_subobject_destructor(&receiver->type_header, nullptr, base, 0, (int)&cleanup_flags, 1);
        append_symbol_to_block_list((SdsNominalRecordCandidate *)call, &destructors);
    }

    SdsNominalRecordCandidate *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class_14 != 'b' ||
            !lib_strcmp(member->name_prefix_30, str_vbst))
            break;
        if ((member->flags_08 & 0x2002000) || header_is_function(&member->type_header_18) ||
            !lib_strcmp(member->name_prefix_30, str_ivbp) ||
            !cxx_type_needs_destruction(&member->type_header_18))
            continue;
        SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object);
        int call = cxx_build_subobject_destructor(&receiver->type_header, member, nullptr, 2, (int)&cleanup_flags, 1);
        append_symbol_to_block_list((SdsNominalRecordCandidate *)call, &destructors);
    }

    SdsNodeCandidate *sequence = reverse_destruction_sequence(destructors);
    if (home_frames_off) {
        if (sequence && !statement_kinds_seen)
            append_expression_sequence(&single_expression_record, sequence);
        return;
    }

    SdsNominalRecordCandidate *hidden_flags = this_symbol->next;
    SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
    SdsNominalRecordCandidate *owner = cxx_current_class;
    SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object);
    SdsNodeCandidate *delete_call = backend_convert_expression_type(cxx_call_operator_delete(receiver, owner), &ccm1q_ref_004b4b40);
    SdsNodeCandidate *should_delete = destructor_flag_condition(hidden_flags, 1);
    append_expression_sequence(&sequence, make_conditional((_BYTE *)should_delete, delete_call, skip));
    if (cleanup_flags && sequence) {
        SdsNodeCandidate *skip_cleanup = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
        sequence = backend_convert_expression_type(sequence, &ccm1q_ref_004b4b40);
        sequence = make_conditional((_BYTE *)object, sequence, skip_cleanup);
    }
    add_or_note_expression((int)sequence);
}

static SdsNodeCandidate *reverse_destruction_sequence(SdsNameListBlock *head)
{
    SdsNodeCandidate *sequence = nullptr;
    for (SdsNameListBlock *block = head; block; block = block->next)
        for (int i = block->count - 1; i >= 0; --i)
            append_expression_sequence(&sequence, (SdsNodeCandidate *)block->records[i]);
    return sequence;
}

static SdsNodeCandidate *destructor_flag_condition(SdsNominalRecordCandidate *hidden_flags, unsigned int mask)
{
    SdsNodeCandidate *mask_value = make_int_constant(mask);
    SdsNodeCandidate *flags_value = make_indirection(make_variable_node((int)hidden_flags));
    return ccm1q_construct_83_85(83, &flags_value->type_header, &mask_value->type_header);
}

static SdsNameListBlock *queue_virtual_base_destructors(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *object, int *cleanup_flags)
{
    if (cxx_current_class->flags_08 & 0x8000)
        return nullptr;
    SdsNominalRecordCandidate *entry = cxx_find_virtual_base_list(cxx_current_class);
    if (!entry)
        return nullptr;

    SdsNameListBlock *virtual_destructors = nullptr;
    for (;;) {
        next_member_record(&entry, &entry);
        if (!entry || entry->record_class_14 != 'b')
            break;
        if (!lib_strcmp(entry->name_prefix_30, str_vbas)) {
            SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object);
            int call = cxx_build_subobject_destructor(&receiver->type_header, entry, nullptr, 0, (int)cleanup_flags, 1);
            append_symbol_to_block_list((SdsNominalRecordCandidate *)call, &virtual_destructors);
        }
    }

    SdsNodeCandidate *sequence = reverse_destruction_sequence(virtual_destructors);
    SdsNameListBlock *head = nullptr;
    if (sequence) {
        SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
        sequence = backend_convert_expression_type(sequence, &ccm1q_ref_004b4b40);
        SdsNodeCandidate *should_destroy_virtual_bases = destructor_flag_condition(this_symbol->next, 2);
        sequence = make_conditional((_BYTE *)should_destroy_virtual_bases, sequence, skip);
        append_symbol_to_block_list((SdsNominalRecordCandidate *)sequence, &head);
    }
    return head;
}
