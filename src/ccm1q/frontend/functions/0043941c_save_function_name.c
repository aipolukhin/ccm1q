/* 0043941c. Save the current function name while parsing its declarator. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate cxx_operator_type __asm__("DAT_004bdbb0");
int __cdecl save_function_name(_DWORD *saved_words) __asm__("FUN_0043941c");

int __cdecl save_function_name(_DWORD *saved_words)
{
    SdsFunctionNameState *saved = (SdsFunctionNameState *)saved_words;
    saved->identifier = backend_save_operand_text(&identifier_text);
    if (!opt_50_dialect)
        return opt_50_dialect;

    saved->explicit_scope = cxx_explicit_scope;
    saved->lookup_pending = cxx_lookup_pending;
    saved->scope_qualifier = cxx_scope_qualifier;
    saved->operator_symbol = cxx_operator_symbol;
    int copy_result = cxx_copy_lookup_state(&saved->lookup_cache, &name_lookup_cache);
    if (cxx_scope_qualifier && !cxx_operator_symbol)
        return copy_words8((unsigned int *)&saved->operator_type, (const unsigned int *)&cxx_operator_type);
    return copy_result;
}
