/* 0043ac8e. Recognize a qualified pseudo-destructor on a pointer to a
 * non-class type. Diagnose the invalid forms at the original token boundary. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int next_token(void) __asm__("FUN_0041a750");
extern char *copy_token_name(void) __asm__("FUN_0041a8da");
extern int cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **, int *, int *, void *, char) __asm__("FUN_00431460");
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int) __asm__("FUN_0042bd75");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *,
                                          SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int unget_token(void) __asm__("FUN_0041a869");
extern char __cdecl ccm_raw_template_message(char *) __asm__("FUN_0048e2a0");
extern SdsClassLookupState cxx_active_lookup __asm__("DAT_004bcc30");
extern int cxx_simple_cast_token_count __asm__("DAT_004a56b8");
extern const unsigned char cxx_simple_cast_tokens[] __asm__("DAT_004a56c0");
extern const unsigned char cxx_simple_cast_type_kinds[] __asm__("DAT_004a56d0");
extern char str_member_expected[] __asm__("s_member_expected_after_->_004a6528");
extern char str_destructor_name_mismatch[] __asm__("s_destructor_name_mismatch_004a6508");
extern char str_erroneous_type_destructor[] __asm__("s_erroneous_type_destructor_specif_004a6548");
void __cdecl cxx_report_bad_member_access(SdsTypeHeaderCandidate *pointer_type) __asm__("FUN_0043ac8e");

void __cdecl cxx_report_bad_member_access(SdsTypeHeaderCandidate *pointer_type)
{
    enum { TOKEN_IDENTIFIER = 57, TOKEN_SCOPE = 53, TOKEN_COMPLEMENT = 41 };
    SdsTypeHeaderCandidate qualified_type;
    SdsClassLookupState lookup;
    SdsTypeHeaderCandidate *base_path;
    int ambiguity;
    int inherited_access;
    SdsNominalRecordCandidate *type_name = 0;
    const int token = next_token();
    if (token == TOKEN_IDENTIFIER) {
        copy_token_name();
        cxx_copy_lookup_state(&lookup, &cxx_active_lookup);
        type_name = cxx_find_in_lookup_scopes(&base_path, &ambiguity, &inherited_access, &lookup, 2);
        if (!type_name || type_name->record_class_14 != 'c') {
            ccm_raw_template_message(str_member_expected);
            return;
        }
        if (ambiguity)
            cxx_report_ambiguous_lookup((int)lookup.scopes[lookup.depth - 1], (int)base_path, 0);
        if (lookup.depth)
            cxx_check_member_access(type_name, 0, lookup.scopes[lookup.depth - 1], base_path, inherited_access, 0, 0);
        qualified_type = type_name->type_header_18;
    } else {
        int i = 0;
        while (i < cxx_simple_cast_token_count && cxx_simple_cast_tokens[i] != token)
            ++i;
        if (i == cxx_simple_cast_token_count) {
            ccm_raw_template_message(str_member_expected);
            return;
        }
        /* Built-in types have no derivation rows. */
        qualified_type = (SdsTypeHeaderCandidate){ .kind_qualifiers = cxx_simple_cast_type_kinds[i] };
    }

    SdsTypeHeaderCandidate pointed_to_type;
    ccm_header_base_step(pointer_type, &pointed_to_type);
    if (!types_assignable((_DWORD *)&qualified_type, (_DWORD *)&pointed_to_type, 16)) {
        ccm_raw_template_message(str_member_expected);
        return;
    }
    if (next_token() != TOKEN_SCOPE || next_token() != TOKEN_COMPLEMENT) {
        ccm_raw_template_message(str_erroneous_type_destructor);
        unget_token();
        return;
    }

    cxx_copy_lookup_state(&lookup, &cxx_active_lookup);
    if (next_token() != token) {
        ccm_raw_template_message(str_destructor_name_mismatch);
        return;
    }
    if (token == TOKEN_IDENTIFIER) {
        copy_token_name();
        SdsNominalRecordCandidate *destructor_name =
            cxx_find_in_lookup_scopes(&base_path, &ambiguity, &inherited_access, &lookup, 2);
        if (destructor_name != type_name) {
            ccm_raw_template_message(str_destructor_name_mismatch);
            return;
        }
    }
    expect_token(13);
    expect_token(14);
}
