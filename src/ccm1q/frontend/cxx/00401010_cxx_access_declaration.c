/* 00401010. Re-declare the access of an inherited member in a derived
 * class. Preserve the original base lookup and member diagnostics. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int identifier_pending __asm__("DAT_004bc3f0");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern SdsClassLookupState cxx_access_scope_names __asm__("DAT_004bc400");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_illegal_access[] __asm__("s_illegal_access_declaration_004a1068");
extern char str_overloaded_varying_access[] __asm__("s_'%s'_overloaded_with_varying_acc_004a10d4");
extern char str_not_base_member[] __asm__("s_'%s'_not_a_member_of_base_class_'_004a10ac");
extern char str_not_a_base_class_of[] __asm__("s_'%s'_not_a_base_class_of_'%s'_004a80a0");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int, SdsNominalRecordCandidate *, int *, int *) __asm__("FUN_0042f8bb");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, SdsTypeHeaderCandidate **, int *, char) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int) __asm__("FUN_0042bd75");
extern char __cdecl ccm_raw_template_message(char *) __asm__("FUN_0048e2a0");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char __cdecl report_error_with_two_texts(char *, int, int) __asm__("FUN_0048e2d0");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_004305d4");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_004348a4");

void __cdecl cxx_access_declaration(SdsNominalRecordCandidate *derived_class, int requested_access) __asm__("FUN_00401010");

void __cdecl cxx_access_declaration(SdsNominalRecordCandidate *derived_class, int requested_access)
{
    SdsNominalRecordCandidate *base_class;
    char lookup_mode;
    if (identifier_pending) {
        identifier_pending = 0;
        lookup_mode = 0;
        base_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
    } else {
        lookup_mode = 2;
        base_class = cxx_access_scope_names.scopes[cxx_access_scope_names.depth - 1];
    }

    int ambiguous;
    int access;
    SdsNominalRecordCandidate *base_path =
        cxx_resolve_accessible_base_path((int)base_class, derived_class, &ambiguous, &access);
    if (!base_path) {
        char *derived_name = cxx_class_name_text(derived_class);
        char *base_name = cxx_class_name_text(base_class);
        report_error_with_two_texts(str_not_a_base_class_of, (int)base_name, (int)derived_name);
        return;
    }
    if (ambiguous) {
        cxx_report_ambiguous_lookup((int)derived_class, (int)base_path, (int)base_class);
        return;
    }

    SdsNominalRecordCandidate *member;
    SdsTypeHeaderCandidate *member_path;
    ambiguous = cxx_find_member_in_class(base_class, &member, &member_path, &access, lookup_mode);
    if (ambiguous < 0) {
        report_error_with_two_texts(str_not_base_member, (int)&identifier_text, (int)base_class->name_prefix_30);
        return;
    }
    if (ambiguous)
        cxx_report_ambiguous_lookup((int)base_class, (int)member_path, 0);
    SdsNominalRecordCandidate *access_path = member_path ? (SdsNominalRecordCandidate *)member_path : base_path;
    if ((member->flags_08 & 0x1800u) != requested_access ||
        (!(access_path->flags_08 & 0x1800u) && (requested_access & 0x1800)) ||
        ((access_path->flags_08 & 0x1000u) && (requested_access & 0x800))) {
        ccm_raw_template_message(str_illegal_access);
    } else if (header_is_function(&member->type_header_18)) {
        for (SdsNominalRecordCandidate *overload = cxx_next_same_name_in_scope(member, 0);
             overload; overload = cxx_next_same_name_in_scope(overload, 0)) {
            if ((overload->flags_08 & 0x1800u) != requested_access) {
                report_error_with_text(str_overloaded_varying_access, (int)&identifier_text);
                break;
            }
        }
    }

    SdsTypeHeaderCandidate base_type = {0};
    make_tagged_type((int)&base_type, (int)access_path);
    SdsNominalRecordCandidate *entry = (SdsNominalRecordCandidate *)add_member_symbol(derived_class, &base_type, requested_access);
    entry->flags_08 |= 0x2000u;
}
