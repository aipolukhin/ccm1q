/* Save the current function name while parsing its declarator. */
#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"

extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern int cxx_explicit_scope;
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern int cxx_operator_symbol;
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState name_lookup_cache;
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern SdsTypeHeader cxx_operator_type;
int __cdecl save_function_name(unsigned int *saved_words);

int __cdecl save_function_name(unsigned int *saved_words)
{
    SdsFunctionNameState *saved = (SdsFunctionNameState *)saved_words;
    saved->identifier = backend_save_operand_text(&identifier_text);
    if (!compiler_options.dialect)
        return compiler_options.dialect;

    saved->explicit_scope = cxx_explicit_scope;
    saved->lookup_pending = cxx_lookup_pending;
    saved->scope_qualifier = cxx_scope_qualifier;
    saved->operator_symbol = cxx_operator_symbol;
    int copy_result = cxx_copy_lookup_state(&saved->lookup_cache, &name_lookup_cache);
    if (cxx_scope_qualifier && !cxx_operator_symbol)
        return copy_words8((unsigned int *)&saved->operator_type, (const unsigned int *)&cxx_operator_type);
    return copy_result;
}
