/* 004394bb. Restore the function name and C++ lookup state saved by the declarator. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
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
int __cdecl restore_function_name(int saved_address) __asm__("FUN_004394bb");

int __cdecl restore_function_name(int saved_address)
{
    const SdsFunctionNameState *saved = (const SdsFunctionNameState *)saved_address;
    ccm_restore_diagnostic_text(&identifier_text, saved->identifier);
    if (!opt_50_dialect)
        return opt_50_dialect;

    cxx_explicit_scope = saved->explicit_scope;
    cxx_lookup_pending = saved->lookup_pending;
    cxx_scope_qualifier = saved->scope_qualifier;
    cxx_operator_symbol = saved->operator_symbol;
    int copy_result = cxx_copy_lookup_state(&name_lookup_cache, &saved->lookup_cache);
    if (cxx_scope_qualifier && !cxx_operator_symbol)
        return copy_words8((unsigned int *)&cxx_operator_type, (const unsigned int *)&saved->operator_type);
    return copy_result;
}
