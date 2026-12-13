/* Re-declare the access of an inherited member in a derived
 * class. Preserve the original base lookup and member diagnostics. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int identifier_pending;
extern SdsClassLookupState name_lookup_cache;
extern SdsClassLookupState cxx_access_scope_names;
extern char identifier_text;
extern char str_illegal_access[];
extern char str_overloaded_varying_access[];
extern char str_not_base_member[];
extern char str_not_a_base_class_of[];
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int, SdsSymbol *, int *, int *);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *, SdsSymbol **, SdsTypeHeader **, int *, char);
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int);
extern char __cdecl ccm_raw_template_message(char *);
extern char __cdecl report_error_with_text(char *, int);
extern char __cdecl report_error_with_two_texts(char *, int, int);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern int __cdecl header_is_function(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *, unsigned int);
extern int __cdecl make_tagged_type(int, int);
extern int __cdecl add_member_symbol(SdsSymbol *, SdsTypeHeader *, int);

void __cdecl cxx_access_declaration(SdsSymbol *derived_class, int requested_access);

void __cdecl cxx_access_declaration(SdsSymbol *derived_class, int requested_access)
{
    SdsSymbol *base_class;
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
    SdsSymbol *base_path =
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

    SdsSymbol *member;
    SdsTypeHeader *member_path;
    ambiguous = cxx_find_member_in_class(base_class, &member, &member_path, &access, lookup_mode);
    if (ambiguous < 0) {
        report_error_with_two_texts(str_not_base_member, (int)&identifier_text, (int)base_class->name);
        return;
    }
    if (ambiguous)
        cxx_report_ambiguous_lookup((int)base_class, (int)member_path, 0);
    SdsSymbol *access_path = member_path ? (SdsSymbol *)member_path : base_path;
    if ((member->flags & 0x1800u) != requested_access ||
        (!(access_path->flags & 0x1800u) && (requested_access & 0x1800)) ||
        ((access_path->flags & 0x1000u) && (requested_access & 0x800))) {
        ccm_raw_template_message(str_illegal_access);
    } else if (header_is_function(&member->type_header)) {
        for (SdsSymbol *overload = cxx_next_same_name_in_scope(member, 0);
             overload; overload = cxx_next_same_name_in_scope(overload, 0)) {
            if ((overload->flags & 0x1800u) != requested_access) {
                report_error_with_text(str_overloaded_varying_access, (int)&identifier_text);
                break;
            }
        }
    }

    SdsTypeHeader base_type = {0};
    make_tagged_type((int)&base_type, (int)access_path);
    SdsSymbol *entry = (SdsSymbol *)add_member_symbol(derived_class, &base_type, requested_access);
    entry->flags |= 0x2000u;
}
