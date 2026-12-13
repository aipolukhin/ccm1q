/* Emit allocation and ordered virtual-base, direct-base, vtable, and member initialization before the constructor body. Whole-image caller discards EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsSymbol *cxx_current_class;
extern unsigned int cxx_constructor_initializer_count;
extern SdsNameListBlock *cxx_constructor_initializer_list;
extern int current_block;
extern int home_frames_off;
extern char str_ivbp[];
extern char str_vbst[];
extern char str_vbas[];
extern char str_ctor[];
extern char str_ctorbgn[];
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern SdsExpression *__cdecl make_indirection(SdsExpression *operand);
extern int __cdecl cxx_allocate_single_object(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_assignment(int operation, SdsExpression *left, SdsExpression *right);
extern int __cdecl make_logical_not(unsigned char *expression);
extern int __cdecl bb_ebcc(ccm1q_expression_view *condition);
extern int bb_beg(void);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern int __cdecl bb_eret(SdsExpression *return_value);
extern void __cdecl set_jump_target(int branch, int target);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_append_virtual_base_initializers(int initializer_chain, int object_expression, SdsSymbol *descriptor, SdsSymbol *current_base, int base_offset);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *left, const char *right);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern int __cdecl cxx_build_subobject_constructor(SdsTypeHeader *source, SdsSymbol *member_record, SdsSymbol *base_record, int constructor_mode);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsExpression *__cdecl cxx_build_vtable_initializers(SdsSymbol *class_record, SdsExpression *object);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type_header);
extern int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern void __cdecl add_or_note_expression(int statement_tree);
void cxx_begin_constructor_body(void);

static SdsExpression *constructor_this_value(SdsSymbol *this_symbol);
static void emit_constructor_allocation(SdsSymbol *this_symbol, SdsExpression *this_value, SdsTypeHeader *this_type, SdsTypeHeader *class_type);
static SdsExpression *virtual_base_initialization(SdsSymbol *this_symbol, SdsExpression *this_value, const SdsNameListBlock *explicit_initializers, SdsTypeHeader *class_type);

void cxx_begin_constructor_body(void)
{
    SdsSymbol *this_symbol = cxx_this_symbol();
    SdsTypeHeader this_type, class_type;
    copy_words8((unsigned int *)&this_type, (const unsigned int *)&this_symbol->type_header);
    ccm_header_base_step(&this_type, &class_type);

    SdsNameListBlock *explicit_initializers = cxx_constructor_initializer_list;
    if (explicit_initializers)
        explicit_initializers = reverse_symbol_list_blocks(explicit_initializers);

    SdsExpression *this_value = constructor_this_value(this_symbol);
    emit_constructor_allocation(this_symbol, this_value, &this_type, &class_type);
    SdsExpression *sequence = virtual_base_initialization(this_symbol, this_value, explicit_initializers, &class_type);

    for (SdsSymbol *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base)) {
        if (base->flags & 0x2000000)
            continue;
        unsigned short index = base->constructor_initializer_slot;
        SdsExpression *expression;
        if (index) {
            expression = (SdsExpression *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else {
            SdsExpression *object = constructor_this_value(this_symbol);
            expression = (SdsExpression *)cxx_build_subobject_constructor(&object->type_header, 0, base, 1);
        }
        append_expression_sequence(&sequence, expression);
    }

    SdsExpression *vtable_target = constructor_this_value(this_symbol);
    append_expression_sequence(&sequence, cxx_build_vtable_initializers(cxx_current_class, vtable_target));
    SdsSymbol *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class != SDS_SYMBOL_MEMBER ||
            !lib_strcmp(member->name, str_vbst))
            break;
        if ((member->flags & 0x2002000) || header_is_function(&member->type_header) ||
            !lib_strcmp(member->name, str_ivbp))
            continue;

        unsigned short index = member->constructor_initializer_slot;
        SdsExpression *expression = 0;
        if (index) {
            expression = (SdsExpression *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else if (cxx_is_constructed_aggregate(&member->type_header) ||
                   cxx_is_array_of_constructed_type(&member->type_header)) {
            SdsExpression *object = constructor_this_value(this_symbol);
            expression = (SdsExpression *)cxx_build_subobject_constructor(&object->type_header, member, 0, 0);
        }
        append_expression_sequence(&sequence, expression);
    }

    if (sequence)
        add_or_note_expression((int)sequence);
    cxx_constructor_initializer_list = 0;
}

static SdsExpression *constructor_this_value(SdsSymbol *this_symbol)
{
    return make_indirection(make_variable_node((int)this_symbol));
}

static void emit_constructor_allocation(SdsSymbol *this_symbol, SdsExpression *this_value, SdsTypeHeader *this_type, SdsTypeHeader *class_type)
{
    SdsExpression *allocation = (SdsExpression *)cxx_allocate_single_object(class_type);
    if (!allocation)
        return;
    allocation = backend_convert_expression_type(allocation, this_type);
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, this_value, allocation);
    if (home_frames_off)
        return;

    /* Enter construction for an existing object or after a successful allocation. */
    SdsExpression *object = constructor_this_value(this_symbol);
    int is_null = make_logical_not((unsigned char *)object);
    int has_object = make_logical_not((unsigned char *)is_null);
    int existing_object = bb_ebcc((ccm1q_expression_view *)has_object);
    bb_beg();
    int allocation_failed = make_logical_not((unsigned char *)assignment);
    int allocation_succeeded = make_logical_not((unsigned char *)allocation_failed);
    int new_object = bb_ebcc((ccm1q_expression_view *)allocation_succeeded);
    bb_beg();
    bb_eret(backend_convert_expression_type(make_int_constant(0), this_type));
    bb_beg();
    set_jump_target(existing_object, current_block);
    set_jump_target(new_object, current_block);
}

static SdsExpression *virtual_base_initialization(SdsSymbol *this_symbol, SdsExpression *this_value, const SdsNameListBlock *explicit_initializers, SdsTypeHeader *class_type)
{
    if (cxx_current_class->flags & 0x8000)
        return 0;
    SdsSymbol *entry = cxx_find_virtual_base_list(cxx_current_class);
    if (!entry)
        return 0;

    SdsExpression *sequence = 0;
    cxx_append_virtual_base_initializers((int)&sequence, (int)this_value, cxx_current_class, cxx_current_class, 0);
    for (;;) {
        next_member_record(&entry, &entry);
        if (!entry || entry->record_class != SDS_SYMBOL_MEMBER)
            break;
        if (lib_strcmp(entry->name, str_vbas))
            continue;
        unsigned short index = entry->constructor_initializer_slot;
        SdsExpression *expression;
        if (index) {
            expression = (SdsExpression *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else {
            SdsExpression *object = constructor_this_value(this_symbol);
            expression = (SdsExpression *)cxx_build_subobject_constructor(&object->type_header, entry, 0, 1);
        }
        append_expression_sequence(&sequence, expression);
    }

    SdsSymbol *constructor_flags = this_symbol->next;
    if (constructor_flags->record_class != SDS_SYMBOL_FRAME_OBJECT || lib_strcmp(constructor_flags->name, str_ctor))
        ccm_template_error(str_ctorbgn);
    SdsExpression *flags_value = constructor_this_value(constructor_flags);
    class_type->kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    class_type->derivation_count = 0;
    SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), class_type);
    sequence = backend_convert_expression_type(sequence, class_type);
    int should_initialize = make_logical_not((unsigned char *)flags_value);
    return make_conditional((unsigned char *)should_initialize, sequence, skip);
}
