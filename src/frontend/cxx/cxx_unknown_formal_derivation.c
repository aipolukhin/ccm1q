/* Lazily creates the derivation and formal descriptor used when a call has no resolved prototype. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"

short push_numbered_scope(void);
extern SdsDerivationEntry *unspecified_formal_derivation;
extern int unknown_formal_derivation_initialized;
int cxx_unknown_formal_derivation(void)
{
  SdsFunctionDescriptor *formals;
  SdsSymbol *formal_end;

  if ( !unknown_formal_derivation_initialized )
  {
    push_numbered_scope();
    formals = (SdsFunctionDescriptor *)ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_LIST, 0);
    formal_end = ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    formal_end->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    formals->declaration_flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    formals->flags_and_parameter_count = SDS_FUNCTION_UNCHECKED_PARAMETERS;
    unspecified_formal_derivation = allocate_derivation_table(1);
    unspecified_formal_derivation->kind_or_flags = SDS_DERIVATION_FUNCTION;
    unspecified_formal_derivation->polymorphic_payload = (unsigned int)formals;
    unknown_formal_derivation_initialized = 1;
  }
  return (int)unspecified_formal_derivation;
}
