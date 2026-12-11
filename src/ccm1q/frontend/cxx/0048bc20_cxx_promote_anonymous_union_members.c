/* 0048bc20. Expose anonymous union members in the surrounding class or
 * scope. Outside a class the member names share one storage declaration. */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern char __cdecl ccm_raw_template_message(const char *) __asm__("FUN_0048e2a0");
extern char __cdecl report_error_with_text(const char *, int) __asm__("FUN_0048e270");
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
extern int __cdecl allocate_member_offset(int *, SdsTypeHeaderCandidate *, int, void **) __asm__("FUN_004345e8");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern int __cdecl nonzero_object_size_candidate(SdsTypeHeaderCandidate *) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *) __asm__("FUN_00486713");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern BOOL nominal_record_unflagged(void) __asm__("FUN_0042a0a9");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *, char) __asm__("FUN_004308cc");
extern void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *, int) __asm__("FUN_0041ceb1");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern short __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *, short) __asm__("FUN_0042ff5d");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern SdsCompilerActionCandidate *__cdecl add_local_decl(unsigned int) __asm__("FUN_00409acf");
extern int ccm_new_internal_name_id(void) __asm__("FUN_004058a7");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_004870a2");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_00486f3a");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern SdsNameListBlock *__cdecl split_symbol_list_at_snapshot(SdsNameListBlock **, SdsNameListBlock *, short) __asm__("FUN_00432287");
extern void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **, SdsNameListBlock *) __asm__("FUN_0043237e");
extern SdsClassLookupState cxx_active_lookup __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern SdsNameListBlock *cxx_pending_names __asm__("DAT_004bcc88");
extern SdsNameListBlock *cxx_class_pending_names __asm__("DAT_004bcc2c");
/* Slots 1..16 are the class scope list heads at 004bcc90. */
extern SdsNameListBlock *cxx_scope_name_blocks[17] __asm__("DAT_004bcc8c");
extern SdsNameListBlock *cxx_anonymous_member_paths __asm__("DAT_004bc3e8");
extern int cxx_anonymous_member_path_count __asm__("DAT_004bc3e4");
extern int allocation_size __asm__("DAT_004bdc20");
extern int current_block_scope __asm__("DAT_004be878");
extern const short *scope_stack_top __asm__("DAT_004bcc24");
extern char identifier_text __asm__("DAT_004be4e0");
void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeaderCandidate *,
                                                SdsNameListBlock *const *, const short *) __asm__("FUN_0048bc20");

void __cdecl cxx_promote_anonymous_union_members(int allocation_mode, int storage_class,
                                                SdsTypeHeaderCandidate *union_type,
                                                SdsNameListBlock *const *saved_scopes, const short *saved_counts)
{
    enum { FILE_SCOPE = 1, STRUCT_MEMBER = 5, UNION_MEMBER = 6 };
    enum { STATIC_STORAGE = 'Y', TYPEDEF_STORAGE = '\\' };
    SdsNominalRecordCandidate *descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(union_type);
    if (storage_class == TYPEDEF_STORAGE) {
        ccm_raw_template_message("typedef must declare a name");
        int depth = 1;
        for (SdsNominalRecordCandidate *record = descriptor; record && depth; record = record->next) {
            record->flags_08 |= 8u;
            if (record->record_class_14 == 'v')
                ++depth;
            if (record->record_class_14 == 'w')
                --depth;
        }
        return;
    }

    char lookup_mode = 0;
    char backing_class = 0;
    unsigned int object_size_or_member_offset = 0;
    unsigned int object_alignment = 0;
    unsigned int segment_kind = 0;
    unsigned short path_index = 0;
    SdsCompilerActionCandidate *backing_action = 0;
    if (allocation_mode == STRUCT_MEMBER || allocation_mode == UNION_MEMBER) {
        if (storage_class == STATIC_STORAGE)
            ccm_raw_template_message("anonymous union cannot be static member");
        object_size_or_member_offset = allocate_member_offset(&allocation_size, union_type, allocation_mode, 0);
    } else {
        if (allocation_mode == FILE_SCOPE || ccm_qualifier_test(union_type, 0x40, 1)
            || (storage_class && storage_class != 'T' && storage_class != 'B')) {
            backing_class = 8;
            if (storage_class != STATIC_STORAGE)
                ccm_raw_template_message("global anonymous union must be static");
            object_size_or_member_offset = nonzero_object_size_candidate(union_type);
            object_alignment = type_alignment(union_type);
            segment_kind = ccm_qualifier_test(union_type, 0x40, 1) ? 2 : 3;
        } else {
            backing_class = '`';
        }
        if (allocation_mode != FILE_SCOPE)
            lookup_mode = 4;
    }

    SdsNominalRecordCandidate *record = descriptor;
    while ((record = record->next) && record->record_class_14 != 'w') {
        const int record_class = record->record_class_14;
        switch (record_class) {
        case 'b':
            if (header_is_function(&record->type_header_18)) {
                ccm_raw_template_message("function member illegal in anonymous union");
                record->type_header_18.kind_qualifiers = 4;
                record->type_header_18.derivation_count = 0;
            }
            /* Fall through for member and typedef names. */
        case 'c': {
            lib_strcpy(&identifier_text, record->name_prefix_30);
            if (record->flags_08 & 0x1800u)
                ccm_raw_template_message("private/protected member illegal in anonymous union");
            if (nominal_record_unflagged()) {
                if (cxx_find_nested_tag(cxx_current_class, lookup_mode))
                    report_error_with_text("member '%s' redefined", (int)&identifier_text);
                cxx_declare_nested_type(&record->type_header_18, (record->record_class_14 == 'c') + 1);
                if (record_class == 'b' && !(record->flags_08 & 0x400u))
                    __builtin_memcpy(&record->flags_04, &object_size_or_member_offset, sizeof(unsigned int));
                __builtin_memcpy(&record->lookup_scope_10, scope_stack_top, sizeof(short));
                break;
            }

            if (ccm_find_internal_symbol(lookup_mode))
                report_error_with_text("identifier '%s' redefined", (int)&identifier_text);
            if (record_class == 'c' || (record->flags_08 & 0x400u)) {
                cxx_insert_symbol_at_scope(record, *scope_stack_top);
                break;
            }

            _DWORD alias_word;
            ccm_create_internal_symbol(&alias_word, &identifier_text, backing_class, 1);
            SdsNominalRecordCandidate *alias = (SdsNominalRecordCandidate *)alias_word;
            if (!backing_action) {
                append_symbol_to_block_list(alias, &cxx_anonymous_member_paths);
                path_index = (unsigned short)cxx_anonymous_member_path_count++;
            }
            alias->type_header_18 = *union_type;
            alias->flags_08 |= 0x2000u;
            __builtin_memcpy(&alias->anonymous_union_path_12, &path_index, sizeof(path_index));
            if (backing_class == '`') {
                __builtin_memset(&alias->flags_04, 0, sizeof(unsigned int));
                alias->flags_08 |= 0x100u;
                __builtin_memcpy(&alias->declaration_block_scope_2c, &current_block_scope, sizeof(current_block_scope));
                if (storage_class == 'B')
                    alias->flags_08 |= 0x1000u;
                if (!backing_action)
                    backing_action = add_local_decl(alias_word);
            } else {
                alias->flags_08 |= 1u;
                if (!backing_action) {
                    char *backing_name = &identifier_text;
                    if (allocation_mode != FILE_SCOPE) {
                        const unsigned int name_id = ccm_new_internal_name_id();
                        __builtin_memcpy(&alias->generated_label_0c, &name_id, sizeof(name_id));
                        backing_name = (char *)gensym(name_id);
                    }
                    backing_action = add_data_space(segment_kind, 0, object_alignment,
                                                    object_size_or_member_offset, backing_name);
                }
            }
            break;
        }
        case 'r':
            while ((*next_parameter_record(&record, &record))->record_class_14 != 's')
                ;
            break;
        case 't':
        case 'v':
        case 'x': {
            lib_strcpy(&identifier_text, record->name_prefix_30);
            if (identifier_text) {
                const int exists = nominal_record_unflagged()
                    ? cxx_find_nested_tag(cxx_current_class, lookup_mode | 1) != 0
                    : ccm_find_internal_symbol(lookup_mode | 1) != 0;
                if (exists) {
                    if (record->flags_08 & 0x80u)
                        report_error_with_text("redefinition of tag '%s'", (int)&identifier_text);
                    else if (record->flags_08 & 0x4000u)
                        report_error_with_text("invalid use of type '%s'", (int)&identifier_text);
                }
            }
            if (nominal_record_unflagged())
                __builtin_memcpy(&record->lookup_scope_10, scope_stack_top, sizeof(short));
            else
                cxx_insert_symbol_at_scope(record, *scope_stack_top);

            unsigned int tag_value;
            __builtin_memcpy(&tag_value, &record->flags_04, sizeof(tag_value));
            if (record_class == 'x' || (record->flags_08 & 0x4000u)
                || (!tag_value && record->type_header_18.kind_qualifiers))
                break;
            if (!nominal_record_unflagged())
                record->flags_08 &= ~0x2000u;
            while ((*next_member_record(&record, &record))->record_class_14 == 'b')
                ;
            if (nominal_record_unflagged())
                set_derivation_at((int)&record->type_header_18, 0, 0, (int)cxx_current_class);
            else
                record->type_header_18.kind_qualifiers = 0;
            if (saved_scopes) {
                for (int i = cxx_active_lookup.depth; i < 16; ++i) {
                    SdsNameListBlock **scope_head = &cxx_scope_name_blocks[i + 1];
                    SdsNameListBlock *added;
                    if (saved_scopes[i])
                        added = split_symbol_list_at_snapshot(scope_head, saved_scopes[i], saved_counts[i]);
                    else {
                        added = *scope_head;
                        *scope_head = 0;
                    }
                    prepend_symbol_list_blocks(&cxx_scope_name_blocks[i], added);
                }
            }
            break;
        }
        default:
            break;
        }
    }

    if (nominal_record_unflagged()) {
        /* Replace the union descriptor with its members in the class chain. */
        SdsNominalRecordCandidate *previous = cxx_current_class;
        while (previous && previous->next != descriptor)
            previous = previous->next;
        if (!previous)
            ccm_template_error("doanon");
        previous->next = descriptor->next;
        SdsNominalRecordCandidate *last = previous->next;
        while (last && last->next != internal_symbol_tail)
            last = last->next;
        if (!last)
            ccm_template_error("doanon");
        last->next = 0;
        internal_symbol_tail = last;
        if (cxx_class_pending_names) {
            cxx_class_pending_names->next = cxx_pending_names;
            cxx_pending_names = cxx_class_pending_names;
        }
    }
}
