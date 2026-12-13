/* Report the identifier and reset lookup scope. A following open parenthesis adds the unknown-formal derivation before recovery. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern char str_undeclared_symbol[];
extern char identifier_text;
extern int cxx_explicit_scope;
extern SdsClassLookupState name_lookup_cache;
extern char __cdecl report_error_with_text(char *format, int reported_text);
extern int peek_token(void);
extern int cxx_unknown_formal_derivation(void);
extern int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int parse_flags, int storage);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *identifier, char symbol_class, int hash_it);
SdsSymbol *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags);

SdsSymbol *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags)
{
    SdsTypeHeader recovery_type;
    report_error_with_text(str_undeclared_symbol, (int)&identifier_text);
    cxx_explicit_scope = 0;
    name_lookup_cache.depth = 0;
    recovery_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    recovery_type.derivation_index = 0;
    recovery_type.derivation_count = 0;
    recovery_type.derivation_table = 0;
    if (peek_token() == TOKEN_LEFT_PAREN) {
        recovery_type.derivation_count = 1;
        recovery_type.derivation_table = (SdsDerivationEntry *)cxx_unknown_formal_derivation();
    }
    if (allow_implicit_declaration || recovery_type.derivation_count)
        return (SdsSymbol *)declare_implicit_symbol(&recovery_type, parse_flags & 4, 0);

    unsigned int symbol_out;
    SdsSymbol *symbol = (SdsSymbol *)*ccm_create_internal_symbol(
        &symbol_out, &identifier_text, SDS_SYMBOL_FRAME_OBJECT, 1);
    symbol->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    symbol->type_header.derivation_count = 0;
    return (SdsSymbol *)symbol_out;
}
