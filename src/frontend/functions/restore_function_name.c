/* Restore the function name and C++ lookup state saved by the declarator. */
#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"

extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern char identifier_text;
extern int cxx_explicit_scope;
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern int cxx_operator_symbol;
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState name_lookup_cache;
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern SdsTypeHeader cxx_operator_type;
int __cdecl restore_function_name(int saved_address);

int __cdecl restore_function_name(int saved_address)
{
    const SdsFunctionNameState *saved = (const SdsFunctionNameState *)saved_address;
    ccm_restore_diagnostic_text(&identifier_text, saved->identifier);
    if (!compiler_options.dialect)
        return compiler_options.dialect;

    cxx_explicit_scope = saved->explicit_scope;
    cxx_lookup_pending = saved->lookup_pending;
    cxx_scope_qualifier = saved->scope_qualifier;
    cxx_operator_symbol = saved->operator_symbol;
    int copy_result = cxx_copy_lookup_state(&name_lookup_cache, &saved->lookup_cache);
    if (cxx_scope_qualifier && !cxx_operator_symbol)
        return copy_words8((unsigned int *)&cxx_operator_type, (const unsigned int *)&saved->operator_type);
    return copy_result;
}
