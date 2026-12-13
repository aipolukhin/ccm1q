/* Attach a friend type unless the class already has that friend.
 * A friend declared here also moves the newly introduced tag records out
 * of the declaring class's symbol chain. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *friend_tag_start;
extern SdsSymbol *internal_symbol_tail;
extern unsigned short *scope_stack_top;
extern SdsClassLookupState cxx_active_lookup;
extern int friend_tag_declared_here;
extern char str_dfrnd[];
extern char friend_record_name[];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_next_friend_class_record(SdsSymbol *);
extern int __cdecl ccm_template_error(char *);
extern short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *, short);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
SdsSymbol *__cdecl cxx_add_friend(SdsSymbol *friend_list, SdsTypeHeader *type);

SdsSymbol *__cdecl cxx_add_friend(SdsSymbol *friend_list, SdsTypeHeader *type)
{
    SdsTypeDescriptor *friend_type = struct_descriptor(type);
    SdsSymbol *record = cxx_current_class;
    while ((record = cxx_next_friend_class_record(record))) {
        if (struct_descriptor(&record->type_header) == friend_type)
            return friend_list;
    }

    if (friend_tag_declared_here) {
        record = cxx_current_class;
        while (record && record->next != friend_tag_start)
            record = record->next;
        if (!record)
            ccm_template_error(str_dfrnd);
        record->next = 0;
        internal_symbol_tail = record;
        friend_list->next = friend_tag_start;
        friend_list = friend_tag_start->next;
        friend_list->next = cxx_current_class;
        if (cxx_active_lookup.depth == 1) {
            cxx_insert_symbol_at_scope(friend_tag_start, 0);
            __builtin_memcpy(&friend_tag_start->lookup_scope, scope_stack_top + 2, sizeof(unsigned short));
        }
    }

    SdsSymbol *friend_record;
    ccm_create_internal_symbol((unsigned int *)&friend_record, friend_record_name, 'i', 0);
    copy_words8((unsigned int *)&friend_record->type_header, (unsigned int *)type);
    return friend_list;
}
