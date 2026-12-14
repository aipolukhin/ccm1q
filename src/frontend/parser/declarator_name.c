/* Preserve the declaration name and lookup context while reading a suffix. */
#include "compiler_abi.h"
#include "record_copy.h"
#include "options_file.h"
#include "cxx_parse_state.h"

char *backend_save_operand_text(char *Source);
extern char identifier_text;
extern int cxx_explicit_scope;
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern int cxx_operator_symbol;
extern SdsClassLookupState name_lookup_cache;
extern SdsTypeHeader cxx_operator_type;
void ccm_restore_diagnostic_text(char *Destination, char *Source);

/* Save the current function name while parsing its declarator. */
void save_function_name(SdsFunctionNameState *saved)
{
  saved->identifier = backend_save_operand_text(&identifier_text);
  if (!compiler_options.dialect)
    return;

  saved->explicit_scope = cxx_explicit_scope;
  saved->lookup_pending = cxx_lookup_pending;
  saved->scope_qualifier = cxx_scope_qualifier;
  saved->operator_symbol = cxx_operator_symbol;
  cxx_copy_lookup_state(&saved->lookup_cache, &name_lookup_cache);
  if (cxx_scope_qualifier && !cxx_operator_symbol)
    copy_type_header(&saved->operator_type, &cxx_operator_type);
}

/* Restore the function name and C++ lookup state saved by the declarator. */
void restore_function_name(const SdsFunctionNameState *saved)
{
  ccm_restore_diagnostic_text(&identifier_text, saved->identifier);
  if (!compiler_options.dialect)
    return;

  cxx_explicit_scope = saved->explicit_scope;
  cxx_lookup_pending = saved->lookup_pending;
  cxx_scope_qualifier = saved->scope_qualifier;
  cxx_operator_symbol = saved->operator_symbol;
  cxx_copy_lookup_state(&name_lookup_cache, &saved->lookup_cache);
  if (cxx_scope_qualifier && !cxx_operator_symbol)
    copy_type_header(&cxx_operator_type, &saved->operator_type);
}
