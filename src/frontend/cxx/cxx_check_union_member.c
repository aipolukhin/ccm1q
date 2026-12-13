/* Diagnose class operations that a union member would need. */
#include "compiler_abi.h"
extern char *__cdecl backend_save_operand_text(char *);
extern void __cdecl ccm_restore_diagnostic_text(char *, char *);
extern int __cdecl cxx_class_has_constructor(const SdsTypeHeader *);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *);
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeader *);
extern char __cdecl report_error_with_text(const char *, int);
extern char identifier_text;
extern SdsSymbol *cxx_user_assignment_operator;
static const char str_union_member_constructor[] =
    "union member '%s' is class with constructor";
static const char str_union_member_destructor[] =
    "union member '%s' is class with destructor";
static const char str_union_member_assignment[] =
    "union member '%s' is class with assignment operator";
void __cdecl cxx_check_union_member(SdsTypeHeader *member_type);

void __cdecl cxx_check_union_member(SdsTypeHeader *member_type)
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
