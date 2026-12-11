/* 00425a0f cxx_begin_constructor_body (READ: IDA. Emit allocation and ordered virtual-base, direct-base, vtable, and member initialization before the constructor body. Whole-image caller discards EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern unsigned int cxx_constructor_initializer_count __asm__("DAT_004b74f0");
extern SdsNameListBlock *cxx_constructor_initializer_list __asm__("DAT_004b74f4");
extern int current_block __asm__("DAT_004bd66c");
extern int home_frames_off __asm__("DAT_004be754");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern char str_ctor[] __asm__("s_:ctor_004a3fb8");
extern char str_ctorbgn[] __asm__("s_ctorbgn_004a4e8c");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *operand) __asm__("FUN_0048b806");
extern int __cdecl cxx_allocate_single_object(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00460684");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_assignment(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern int __cdecl make_logical_not(_BYTE *expression) __asm__("FUN_0048b62d");
extern int __cdecl bb_ebcc(ccm1q_node_candidate *condition) __asm__("FUN_00408da0");
extern int bb_beg(void) __asm__("FUN_00407a5a");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern int __cdecl bb_eret(SdsNodeCandidate *return_value) __asm__("FUN_00409125");
extern void __cdecl set_jump_target(int branch, int target) __asm__("FUN_00409767");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_append_virtual_base_initializers(int initializer_chain, int object_expression, SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *current_base, int base_offset) __asm__("FUN_0041e109");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *left, const char *right) __asm__("_strcmp");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern int __cdecl cxx_build_subobject_constructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *member_record, SdsNominalRecordCandidate *base_record, int constructor_mode) __asm__("FUN_0042771f");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object) __asm__("FUN_0048cfb8");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f697");
extern int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern void __cdecl add_or_note_expression(int statement_tree) __asm__("FUN_0042bf31");
void cxx_begin_constructor_body(void) __asm__("FUN_00425a0f");

static SdsNodeCandidate *constructor_this_value(SdsNominalRecordCandidate *this_symbol);
static void emit_constructor_allocation(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *this_value, SdsTypeHeaderCandidate *this_type, SdsTypeHeaderCandidate *class_type);
static SdsNodeCandidate *virtual_base_initialization(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *this_value, const SdsNameListBlock *explicit_initializers, SdsTypeHeaderCandidate *class_type);

void cxx_begin_constructor_body(void)
{
    SdsNominalRecordCandidate *this_symbol = cxx_this_symbol();
    SdsTypeHeaderCandidate this_type, class_type;
    copy_words8((unsigned int *)&this_type, (const unsigned int *)&this_symbol->type_header_18);
    ccm_header_base_step(&this_type, &class_type);

    SdsNameListBlock *explicit_initializers = cxx_constructor_initializer_list;
    if (explicit_initializers)
        explicit_initializers = reverse_symbol_list_blocks(explicit_initializers);

    SdsNodeCandidate *this_value = constructor_this_value(this_symbol);
    emit_constructor_allocation(this_symbol, this_value, &this_type, &class_type);
    SdsNodeCandidate *sequence = virtual_base_initialization(this_symbol, this_value, explicit_initializers, &class_type);

    for (SdsNominalRecordCandidate *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base)) {
        if (base->flags_08 & 0x2000000)
            continue;
        unsigned short index = base->constructor_initializer_slot_12;
        SdsNodeCandidate *expression;
        if (index) {
            expression = (SdsNodeCandidate *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else {
            SdsNodeCandidate *object = constructor_this_value(this_symbol);
            expression = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object->type_header, nullptr, base, 1);
        }
        append_expression_sequence(&sequence, expression);
    }

    SdsNodeCandidate *vtable_target = constructor_this_value(this_symbol);
    append_expression_sequence(&sequence, cxx_build_vtable_initializers(cxx_current_class, vtable_target));
    SdsNominalRecordCandidate *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class_14 != 'b' ||
            !lib_strcmp(member->name_prefix_30, str_vbst))
            break;
        if ((member->flags_08 & 0x2002000) || header_is_function(&member->type_header_18) ||
            !lib_strcmp(member->name_prefix_30, str_ivbp))
            continue;

        unsigned short index = member->constructor_initializer_slot_12;
        SdsNodeCandidate *expression = nullptr;
        if (index) {
            expression = (SdsNodeCandidate *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else if (cxx_is_constructed_aggregate(&member->type_header_18) ||
                   cxx_is_array_of_constructed_type(&member->type_header_18)) {
            SdsNodeCandidate *object = constructor_this_value(this_symbol);
            expression = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object->type_header, member, nullptr, 0);
        }
        append_expression_sequence(&sequence, expression);
    }

    if (sequence)
        add_or_note_expression((int)sequence);
    cxx_constructor_initializer_list = nullptr;
}

static SdsNodeCandidate *constructor_this_value(SdsNominalRecordCandidate *this_symbol)
{
    return make_indirection(make_variable_node((int)this_symbol));
}

static void emit_constructor_allocation(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *this_value, SdsTypeHeaderCandidate *this_type, SdsTypeHeaderCandidate *class_type)
{
    SdsNodeCandidate *allocation = (SdsNodeCandidate *)cxx_allocate_single_object(class_type);
    if (!allocation)
        return;
    allocation = backend_convert_expression_type(allocation, this_type);
    SdsNodeCandidate *assignment = make_assignment(51, this_value, allocation);
    if (home_frames_off)
        return;

    /* Enter construction for an existing object or after a successful allocation. */
    SdsNodeCandidate *object = constructor_this_value(this_symbol);
    int is_null = make_logical_not((_BYTE *)object);
    int has_object = make_logical_not((_BYTE *)is_null);
    int existing_object = bb_ebcc((ccm1q_node_candidate *)has_object);
    bb_beg();
    int allocation_failed = make_logical_not((_BYTE *)assignment);
    int allocation_succeeded = make_logical_not((_BYTE *)allocation_failed);
    int new_object = bb_ebcc((ccm1q_node_candidate *)allocation_succeeded);
    bb_beg();
    bb_eret(backend_convert_expression_type(make_int_constant(0), this_type));
    bb_beg();
    set_jump_target(existing_object, current_block);
    set_jump_target(new_object, current_block);
}

static SdsNodeCandidate *virtual_base_initialization(SdsNominalRecordCandidate *this_symbol, SdsNodeCandidate *this_value, const SdsNameListBlock *explicit_initializers, SdsTypeHeaderCandidate *class_type)
{
    if (cxx_current_class->flags_08 & 0x8000)
        return nullptr;
    SdsNominalRecordCandidate *entry = cxx_find_virtual_base_list(cxx_current_class);
    if (!entry)
        return nullptr;

    SdsNodeCandidate *sequence = nullptr;
    cxx_append_virtual_base_initializers((int)&sequence, (int)this_value, cxx_current_class, cxx_current_class, 0);
    for (;;) {
        next_member_record(&entry, &entry);
        if (!entry || entry->record_class_14 != 'b')
            break;
        if (lib_strcmp(entry->name_prefix_30, str_vbas))
            continue;
        unsigned short index = entry->constructor_initializer_slot_12;
        SdsNodeCandidate *expression;
        if (index) {
            expression = (SdsNodeCandidate *)get_compiler_list_entry(explicit_initializers, index - 1, cxx_constructor_initializer_count, 1);
        } else {
            SdsNodeCandidate *object = constructor_this_value(this_symbol);
            expression = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object->type_header, entry, nullptr, 1);
        }
        append_expression_sequence(&sequence, expression);
    }

    SdsNominalRecordCandidate *constructor_flags = this_symbol->next;
    if (constructor_flags->record_class_14 != 96 || lib_strcmp(constructor_flags->name_prefix_30, str_ctor))
        ccm_template_error(str_ctorbgn);
    SdsNodeCandidate *flags_value = constructor_this_value(constructor_flags);
    class_type->kind_qualifiers = 1;
    class_type->derivation_count = 0;
    SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), class_type);
    sequence = backend_convert_expression_type(sequence, class_type);
    int should_initialize = make_logical_not((_BYTE *)flags_value);
    return make_conditional((_BYTE *)should_initialize, sequence, skip);
}
