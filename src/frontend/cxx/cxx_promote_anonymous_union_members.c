/* Expose anonymous union members in the surrounding class or
 * scope. Outside a class the member names share one storage declaration. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern char __cdecl ccm_raw_template_message(const char *);
extern char __cdecl report_error_with_text(const char *, int);
extern char __cdecl ccm_template_error(const char *);
extern int __cdecl allocate_member_offset(int *, SdsTypeHeader *, int, void **);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern int __cdecl nonzero_object_size_candidate(SdsTypeHeader *);
extern int __cdecl type_alignment(SdsTypeHeader *);
extern int __cdecl header_is_function(SdsTypeHeader *);
extern char *__cdecl lib_strcpy(char *, const char *);
extern int nominal_record_unflagged(void);
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *, char);
extern void __cdecl cxx_declare_nested_type(SdsTypeHeader *, int);
extern int __cdecl ccm_find_internal_symbol(char);
extern short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *, short);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern SdsAction *__cdecl add_local_decl(unsigned int);
extern int ccm_new_internal_name_id(void);
extern unsigned char *__cdecl gensym(unsigned int);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **, SdsSymbol **);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **, SdsSymbol **);
extern int __cdecl set_derivation_at(int, int, int, int);
extern SdsNameListBlock *__cdecl split_symbol_list_at_snapshot(SdsNameListBlock **, SdsNameListBlock *, short);
extern void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **, SdsNameListBlock *);
extern SdsClassLookupState cxx_active_lookup;
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *internal_symbol_tail;
extern SdsNameListBlock *cxx_pending_names;
extern SdsNameListBlock *cxx_class_pending_names;
/* Slots 1..16 are the class scope list heads at cxx_class_scopes. */
extern SdsNameListBlock *cxx_scope_name_blocks[17];
extern SdsNameListBlock *cxx_anonymous_member_paths;
extern int cxx_anonymous_member_path_count;
extern int allocation_size;
extern int current_block_scope;
extern const short *scope_stack_top;
extern char identifier_text;
void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeader *,
                                                SdsNameListBlock *const *, const short *);

void __cdecl cxx_promote_anonymous_union_members(int allocation_mode, int storage_class,
                                                SdsTypeHeader *union_type,
                                                SdsNameListBlock *const *saved_scopes, const short *saved_counts)
{
    enum { FILE_SCOPE = 1, STRUCT_MEMBER = 5, UNION_MEMBER = 6 };
    enum { STATIC_STORAGE = 'Y', TYPEDEF_STORAGE = '\\' };
    SdsSymbol *descriptor = (SdsSymbol *)ccm_function_descriptor(union_type);
    if (storage_class == TYPEDEF_STORAGE) {
        ccm_raw_template_message("typedef must declare a name");
        int depth = 1;
        for (SdsSymbol *record = descriptor; record && depth; record = record->next) {
            record->flags |= 8u;
            if (record->record_class == SDS_SYMBOL_UNION_TAG)
                ++depth;
            if (record->record_class == SDS_SYMBOL_UNION_END)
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
    SdsAction *backing_action = 0;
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

    SdsSymbol *record = descriptor;
    while ((record = record->next) && record->record_class != SDS_SYMBOL_UNION_END) {
        const int record_class = record->record_class;
        switch (record_class) {
        case 'b':
            if (header_is_function(&record->type_header)) {
                ccm_raw_template_message("function member illegal in anonymous union");
                record->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
                record->type_header.derivation_count = 0;
            }
            /* Fall through for member and typedef names. */
        case 'c': {
            lib_strcpy(&identifier_text, record->name);
            if (record->flags & 0x1800u)
                ccm_raw_template_message("private/protected member illegal in anonymous union");
            if (nominal_record_unflagged()) {
                if (cxx_find_nested_tag(cxx_current_class, lookup_mode))
                    report_error_with_text("member '%s' redefined", (int)&identifier_text);
                cxx_declare_nested_type(&record->type_header, (record->record_class == SDS_SYMBOL_TYPEDEF) + 1);
                if (record_class == 'b' && !(record->flags & 0x400u))
                    __builtin_memcpy(&record->payload, &object_size_or_member_offset, sizeof(unsigned int));
                __builtin_memcpy(&record->lookup_scope, scope_stack_top, sizeof(short));
                break;
            }

            if (ccm_find_internal_symbol(lookup_mode))
                report_error_with_text("identifier '%s' redefined", (int)&identifier_text);
            if (record_class == 'c' || (record->flags & 0x400u)) {
                cxx_insert_symbol_at_scope(record, *scope_stack_top);
                break;
            }

            unsigned int alias_word;
            ccm_create_internal_symbol(&alias_word, &identifier_text, backing_class, 1);
            SdsSymbol *alias = (SdsSymbol *)alias_word;
            if (!backing_action) {
                append_symbol_to_block_list(alias, &cxx_anonymous_member_paths);
                path_index = (unsigned short)cxx_anonymous_member_path_count++;
            }
            alias->type_header = *union_type;
            alias->flags |= 0x2000u;
            __builtin_memcpy(&alias->anonymous_union_path, &path_index, sizeof(path_index));
            if (backing_class == '`') {
                __builtin_memset(&alias->payload, 0, sizeof(unsigned int));
                alias->flags |= 0x100u;
                __builtin_memcpy(&alias->declaration_block_scope, &current_block_scope, sizeof(current_block_scope));
                if (storage_class == 'B')
                    alias->flags |= 0x1000u;
                if (!backing_action)
                    backing_action = add_local_decl(alias_word);
            } else {
                alias->flags |= 1u;
                if (!backing_action) {
                    char *backing_name = &identifier_text;
                    if (allocation_mode != FILE_SCOPE) {
                        const unsigned int name_id = ccm_new_internal_name_id();
                        __builtin_memcpy(&alias->generated_label, &name_id, sizeof(name_id));
                        backing_name = (char *)gensym(name_id);
                    }
                    backing_action = add_data_space(segment_kind, 0, object_alignment,
                                                    object_size_or_member_offset, backing_name);
                }
            }
            break;
        }
        case 'r':
            while ((*next_parameter_record(&record, &record))->record_class != SDS_SYMBOL_FORMAL_END)
                ;
            break;
        case 't':
        case 'v':
        case 'x': {
            lib_strcpy(&identifier_text, record->name);
            if (identifier_text) {
                const int exists = nominal_record_unflagged()
                    ? cxx_find_nested_tag(cxx_current_class, lookup_mode | 1) != 0
                    : ccm_find_internal_symbol(lookup_mode | 1) != 0;
                if (exists) {
                    if (record->flags & 0x80u)
                        report_error_with_text("redefinition of tag '%s'", (int)&identifier_text);
                    else if (record->flags & 0x4000u)
                        report_error_with_text("invalid use of type '%s'", (int)&identifier_text);
                }
            }
            if (nominal_record_unflagged())
                __builtin_memcpy(&record->lookup_scope, scope_stack_top, sizeof(short));
            else
                cxx_insert_symbol_at_scope(record, *scope_stack_top);

            unsigned int tag_value;
            __builtin_memcpy(&tag_value, &record->payload, sizeof(tag_value));
            if (record_class == 'x' || (record->flags & 0x4000u)
                || (!tag_value && record->type_header.kind_qualifiers))
                break;
            if (!nominal_record_unflagged())
                record->flags &= ~0x2000u;
            while ((*next_member_record(&record, &record))->record_class == SDS_SYMBOL_MEMBER)
                ;
            if (nominal_record_unflagged())
                set_derivation_at((int)&record->type_header, 0, 0, (int)cxx_current_class);
            else
                record->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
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
        SdsSymbol *previous = cxx_current_class;
        while (previous && previous->next != descriptor)
            previous = previous->next;
        if (!previous)
            ccm_template_error("doanon");
        previous->next = descriptor->next;
        SdsSymbol *last = previous->next;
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
