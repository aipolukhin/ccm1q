/* 0048c4b1. Build an expression for a member exposed by an anonymous
 * union. Its alias identifies the common backing object. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int) __asm__("FUN_004320d0");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern int __cdecl make_address_of(_BYTE *) __asm__("FUN_0048b16c");
extern int __cdecl make_symbol_value(int, int, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_00486f3a");
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *, char, int) __asm__("FUN_00485e81");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *, unsigned int, SdsTypeHeaderCandidate *) __asm__("FUN_0042c265");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern SdsNameListBlock *cxx_anonymous_member_paths __asm__("DAT_004bc3e8");
extern int cxx_anonymous_member_path_count __asm__("DAT_004bc3e4");
extern char identifier_text __asm__("DAT_004be4e0");
SdsNodeCandidate *__cdecl cxx_anonymous_union_member_expression(const SdsNominalRecordCandidate *) __asm__("FUN_0048c4b1");

SdsNodeCandidate *__cdecl cxx_anonymous_union_member_expression(const SdsNominalRecordCandidate *alias)
{
    unsigned short path_index;
    __builtin_memcpy(&path_index, &alias->anonymous_union_path_12, sizeof(path_index));
    SdsNominalRecordCandidate *backing = (SdsNominalRecordCandidate *)get_compiler_list_entry(
        cxx_anonymous_member_paths, path_index, cxx_anonymous_member_path_count, 0);
    SdsTypeHeaderCandidate union_type = backing->type_header_18;
    SdsNodeCandidate *base_address;
    if (backing->record_class_14 == '`') {
        backing->flags_08 |= 2u;
        base_address = (SdsNodeCandidate *)make_address_of((_BYTE *)make_variable_node((int)backing));
    } else {
        base_address = make_address_of_function(make_symbol_value((int)backing, (int)&union_type, 0));
    }

    SdsNominalRecordCandidate *member = (SdsNominalRecordCandidate *)ccm_function_descriptor(&union_type);
    do {
        next_member_record(&member, &member);
        if (!member || member->record_class_14 != 'b') {
            ccm_template_error("anonref");
            return 0;
        }
    } while (lib_strcmp(&identifier_text, member->name_prefix_30));

    SdsTypeHeaderCandidate member_type = member->type_header_18;
    if (ccm_qualifier_test(&union_type, 0x40, 1))
        add_type_qualifier(&member_type, 0x40, 1);
    if (ccm_qualifier_test(&union_type, 0x80, 2))
        add_type_qualifier(&member_type, (char)0x80, 2);
    SdsNodeCandidate *offset = cxx_make_offset_argument_pair(base_address, 0, &member_type);
    return (SdsNodeCandidate *)make_indirection((_BYTE *)offset);
}
