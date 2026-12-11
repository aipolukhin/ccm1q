/* 00401282. Attach a friend type unless the class already has that friend.
 * A friend declared here also moves the newly introduced tag records out
 * of the declaring class's symbol chain. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *friend_tag_start __asm__("DAT_004bc3ec");
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern SdsClassLookupState cxx_active_lookup __asm__("DAT_004bcc30");
extern int friend_tag_declared_here __asm__("DAT_004bc444");
extern char str_dfrnd[] __asm__("s_dfrnd_004a10f8");
extern char friend_record_name[] __asm__("DAT_004a1100");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_next_friend_class_record(SdsNominalRecordCandidate *) __asm__("FUN_004301d8");
extern int __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern short __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *, short) __asm__("FUN_0042ff5d");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
SdsNominalRecordCandidate *__cdecl cxx_add_friend(SdsNominalRecordCandidate *friend_list, SdsTypeHeaderCandidate *type) __asm__("FUN_00401282");

SdsNominalRecordCandidate *__cdecl cxx_add_friend(SdsNominalRecordCandidate *friend_list, SdsTypeHeaderCandidate *type)
{
    SdsTypeDescriptorCandidate *friend_type = struct_descriptor(type);
    SdsNominalRecordCandidate *record = cxx_current_class;
    while ((record = cxx_next_friend_class_record(record))) {
        if (struct_descriptor(&record->type_header_18) == friend_type)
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
            __builtin_memcpy(&friend_tag_start->lookup_scope_10, scope_stack_top + 2, sizeof(unsigned short));
        }
    }

    SdsNominalRecordCandidate *friend_record;
    ccm_create_internal_symbol((_DWORD *)&friend_record, friend_record_name, 'i', 0);
    copy_words8((_DWORD *)&friend_record->type_header_18, (_DWORD *)type);
    return friend_list;
}
