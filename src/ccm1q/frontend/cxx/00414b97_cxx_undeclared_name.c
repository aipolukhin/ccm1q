/* 00414b97 cxx_undeclared_name (READ: IDA. Report the identifier and reset lookup scope. A following open parenthesis adds the unknown-formal derivation before recovery.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char str_undeclared_symbol[] __asm__("s_undeclared_symbol_'%s'_004a65d8");
extern char identifier_text __asm__("DAT_004be4e0");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");
extern int peek_token(void) __asm__("FUN_0041a8b7");
extern int cxx_unknown_formal_derivation(void) __asm__("FUN_00416765");
extern int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int parse_flags, int storage) __asm__("FUN_00434dc5");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *identifier, char symbol_class, int hash_it) __asm__("FUN_004291f5");
SdsNominalRecordCandidate *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags) __asm__("FUN_00414b97");

SdsNominalRecordCandidate *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags)
{
    SdsTypeHeaderCandidate recovery_type;
    report_error_with_text(str_undeclared_symbol, (int)&identifier_text);
    cxx_explicit_scope = 0;
    name_lookup_cache.depth = 0;
    recovery_type.kind_qualifiers = 4;
    recovery_type.derivation_index = 0;
    recovery_type.derivation_count = 0;
    recovery_type.derivation_table = nullptr;
    if (peek_token() == 13) {
        recovery_type.derivation_count = 1;
        recovery_type.derivation_table = (SdsDerivationEntryCandidate *)cxx_unknown_formal_derivation();
    }
    if (allow_implicit_declaration || recovery_type.derivation_count)
        return (SdsNominalRecordCandidate *)declare_implicit_symbol(&recovery_type, parse_flags & 4, 0);

    _DWORD symbol_out;
    SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(
        &symbol_out, &identifier_text, 96, 1);
    symbol->type_header_18.kind_qualifiers = 4;
    symbol->type_header_18.derivation_count = 0;
    return (SdsNominalRecordCandidate *)symbol_out;
}
