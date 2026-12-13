/* Recognize a qualified pseudo-destructor on a pointer to a
 * non-class type. Diagnose the invalid forms at the original token boundary. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int next_token(void);
extern char *copy_token_name(void);
extern int cxx_copy_lookup_state(void *, const void *);
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **, int *, int *, void *, char);
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int);
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *,
                                          SdsTypeHeader *, int, SdsTypeHeader *, int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int __cdecl expect_token(int);
extern int unget_token(void);
extern char __cdecl ccm_raw_template_message(char *);
extern SdsClassLookupState cxx_active_lookup;
extern int cxx_simple_cast_token_count;
extern const unsigned char cxx_simple_cast_tokens[];
extern const unsigned char cxx_simple_cast_type_kinds[];
extern char str_member_expected[];
extern char str_destructor_name_mismatch[];
extern char str_erroneous_type_destructor[];
void __cdecl cxx_report_bad_member_access(SdsTypeHeader *pointer_type);

void __cdecl cxx_report_bad_member_access(SdsTypeHeader *pointer_type)
{
    enum { TOKEN_IDENTIFIER = 57, TOKEN_SCOPE = 53, TOKEN_COMPLEMENT = 41 };
    SdsTypeHeader qualified_type;
    SdsClassLookupState lookup;
    SdsTypeHeader *base_path;
    int ambiguity;
    int inherited_access;
    SdsSymbol *type_name = 0;
    const int token = next_token();
    if (token == TOKEN_IDENTIFIER) {
        copy_token_name();
        cxx_copy_lookup_state(&lookup, &cxx_active_lookup);
        type_name = cxx_find_in_lookup_scopes(&base_path, &ambiguity, &inherited_access, &lookup, 2);
        if (!type_name || type_name->record_class != SDS_SYMBOL_TYPEDEF) {
            ccm_raw_template_message(str_member_expected);
            return;
        }
        if (ambiguity)
            cxx_report_ambiguous_lookup((int)lookup.scopes[lookup.depth - 1], (int)base_path, 0);
        if (lookup.depth)
            cxx_check_member_access(type_name, 0, lookup.scopes[lookup.depth - 1], base_path, inherited_access, 0, 0);
        qualified_type = type_name->type_header;
    } else {
        int i = 0;
        while (i < cxx_simple_cast_token_count && cxx_simple_cast_tokens[i] != token)
            ++i;
        if (i == cxx_simple_cast_token_count) {
            ccm_raw_template_message(str_member_expected);
            return;
        }
        /* Built-in types have no derivation rows. */
        qualified_type = (SdsTypeHeader){ .kind_qualifiers = cxx_simple_cast_type_kinds[i] };
    }

    SdsTypeHeader pointed_to_type;
    ccm_header_base_step(pointer_type, &pointed_to_type);
    if (!types_assignable((unsigned int *)&qualified_type, (unsigned int *)&pointed_to_type, 16)) {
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
        SdsSymbol *destructor_name =
            cxx_find_in_lookup_scopes(&base_path, &ambiguity, &inherited_access, &lookup, 2);
        if (destructor_name != type_name) {
            ccm_raw_template_message(str_destructor_name_mismatch);
            return;
        }
    }
    expect_token(TOKEN_LEFT_PAREN);
    expect_token(TOKEN_RIGHT_PAREN);
}
