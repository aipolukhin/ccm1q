/* 0048c65a. Diagnose class operations that a union member would need. */
#include "ccm1q_raw.h"
extern char *__cdecl backend_save_operand_text(char *) __asm__("FUN_0041a62d");
extern void __cdecl ccm_restore_diagnostic_text(char *, char *) __asm__("FUN_0041a722");
extern int __cdecl cxx_class_has_constructor(const SdsTypeHeaderCandidate *) __asm__("FUN_00426c96");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeaderCandidate *) __asm__("FUN_0041ddeb");
extern char __cdecl report_error_with_text(const char *, int) __asm__("FUN_0048e270");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *cxx_user_assignment_operator __asm__("DAT_004bdca8");
static const char str_union_member_constructor[] =
    "union member '%s' is class with constructor";
static const char str_union_member_destructor[] =
    "union member '%s' is class with destructor";
static const char str_union_member_assignment[] =
    "union member '%s' is class with assignment operator";
void __cdecl cxx_check_union_member(SdsTypeHeaderCandidate *member_type) __asm__("FUN_0048c65a");

void __cdecl cxx_check_union_member(SdsTypeHeaderCandidate *member_type)
{
    char *saved_member_name = backend_save_operand_text(&identifier_text);
    cxx_user_assignment_operator = 0;
    const int has_constructor = cxx_class_has_constructor(member_type);
    const int needs_destruction = cxx_type_needs_destruction(member_type);
    /* The traversal also detects members that need only synthesized assignment. */
    const int has_user_assignment = cxx_subobject_requires_copy_assignment(member_type)
                                    && cxx_user_assignment_operator;
    ccm_restore_diagnostic_text(&identifier_text, saved_member_name);
    if (has_constructor)
        report_error_with_text(str_union_member_constructor, (int)&identifier_text);
    if (needs_destruction)
        report_error_with_text(str_union_member_destructor, (int)&identifier_text);
    if (has_user_assignment)
        report_error_with_text(str_union_member_assignment, (int)&identifier_text);
}
