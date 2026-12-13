/* Destroy members and base subobjects in reverse order, then conditionally call operator delete in the ordinary pass. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsSymbol *cxx_current_class;
extern int home_frames_off;
extern int statement_kinds_seen;
extern SdsExpression *single_expression_record;
extern SdsTypeHeader void_type_header;
extern char str_ivbp[];
extern char str_vbst[];
extern char str_vbas[];
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern SdsExpression *__cdecl make_indirection(SdsExpression *operand);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *left, const char *right);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern int __cdecl cxx_build_subobject_destructor(SdsTypeHeader *source, SdsSymbol *member_record, SdsSymbol *base_record, int destructor_flags, int cleanup_flags, int call_existing_destructor);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_bitwise_expression(int operation, SdsTypeHeader *left, SdsTypeHeader *right);
extern SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_call_operator_delete(SdsExpression *node, SdsSymbol *descriptor);
extern void __cdecl add_or_note_expression(int statement_tree);
void cxx_finish_destructor_body(void);

static SdsExpression *reverse_destruction_sequence(SdsNameListBlock *head);
static SdsExpression *destructor_flag_condition(SdsSymbol *hidden_flags, unsigned int mask);
static SdsNameListBlock *queue_virtual_base_destructors(SdsSymbol *this_symbol, SdsExpression *object, int *cleanup_flags);

void cxx_finish_destructor_body(void)
{
    int cleanup_flags = 0;
    SdsSymbol *this_symbol = cxx_this_symbol();
    SdsExpression *object = make_indirection(make_variable_node((int)this_symbol));
    SdsNameListBlock *destructors = queue_virtual_base_destructors(this_symbol, object, &cleanup_flags);

    for (SdsSymbol *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base)) {
        if (base->flags & 0x2000000)
            continue;
        SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object);
        int call = cxx_build_subobject_destructor(&receiver->type_header, 0, base, 0, (int)&cleanup_flags, 1);
        append_symbol_to_block_list((SdsSymbol *)call, &destructors);
    }

    SdsSymbol *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class != SDS_SYMBOL_MEMBER ||
            !lib_strcmp(member->name, str_vbst))
            break;
        if ((member->flags & 0x2002000) || header_is_function(&member->type_header) ||
            !lib_strcmp(member->name, str_ivbp) ||
            !cxx_type_needs_destruction(&member->type_header))
            continue;
        SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object);
        int call = cxx_build_subobject_destructor(&receiver->type_header, member, 0, 2, (int)&cleanup_flags, 1);
        append_symbol_to_block_list((SdsSymbol *)call, &destructors);
    }

    SdsExpression *sequence = reverse_destruction_sequence(destructors);
    if (home_frames_off) {
        if (sequence && !statement_kinds_seen)
            append_expression_sequence(&single_expression_record, sequence);
        return;
    }

    SdsSymbol *hidden_flags = this_symbol->next;
    SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), &void_type_header);
    SdsSymbol *owner = cxx_current_class;
    SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object);
    SdsExpression *delete_call = backend_convert_expression_type(cxx_call_operator_delete(receiver, owner), &void_type_header);
    SdsExpression *should_delete = destructor_flag_condition(hidden_flags, 1);
    append_expression_sequence(&sequence, make_conditional((unsigned char *)should_delete, delete_call, skip));
    if (cleanup_flags && sequence) {
        SdsExpression *skip_cleanup = backend_convert_expression_type(make_int_constant(0), &void_type_header);
        sequence = backend_convert_expression_type(sequence, &void_type_header);
        sequence = make_conditional((unsigned char *)object, sequence, skip_cleanup);
    }
    add_or_note_expression((int)sequence);
}

static SdsExpression *reverse_destruction_sequence(SdsNameListBlock *head)
{
    SdsExpression *sequence = 0;
    for (SdsNameListBlock *block = head; block; block = block->next)
        for (int i = block->count - 1; i >= 0; --i)
            append_expression_sequence(&sequence, (SdsExpression *)block->records[i]);
    return sequence;
}

static SdsExpression *destructor_flag_condition(SdsSymbol *hidden_flags, unsigned int mask)
{
    SdsExpression *mask_value = make_int_constant(mask);
    SdsExpression *flags_value = make_indirection(make_variable_node((int)hidden_flags));
    return make_bitwise_expression(EXPR_BITWISE_AND, &flags_value->type_header, &mask_value->type_header);
}

static SdsNameListBlock *queue_virtual_base_destructors(SdsSymbol *this_symbol, SdsExpression *object, int *cleanup_flags)
{
    if (cxx_current_class->flags & 0x8000)
        return 0;
    SdsSymbol *entry = cxx_find_virtual_base_list(cxx_current_class);
    if (!entry)
        return 0;

    SdsNameListBlock *virtual_destructors = 0;
    for (;;) {
        next_member_record(&entry, &entry);
        if (!entry || entry->record_class != SDS_SYMBOL_MEMBER)
            break;
        if (!lib_strcmp(entry->name, str_vbas)) {
            SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object);
            int call = cxx_build_subobject_destructor(&receiver->type_header, entry, 0, 0, (int)cleanup_flags, 1);
            append_symbol_to_block_list((SdsSymbol *)call, &virtual_destructors);
        }
    }

    SdsExpression *sequence = reverse_destruction_sequence(virtual_destructors);
    SdsNameListBlock *head = 0;
    if (sequence) {
        SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), &void_type_header);
        sequence = backend_convert_expression_type(sequence, &void_type_header);
        SdsExpression *should_destroy_virtual_bases = destructor_flag_condition(this_symbol->next, 2);
        sequence = make_conditional((unsigned char *)should_destroy_virtual_bases, sequence, skip);
        append_symbol_to_block_list((SdsSymbol *)sequence, &head);
    }
    return head;
}
