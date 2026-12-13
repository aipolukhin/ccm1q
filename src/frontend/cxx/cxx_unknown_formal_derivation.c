/* Lazily creates the derivation and formal descriptor used when a call has no resolved prototype. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"

short push_numbered_scope(void);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
int *allocate_derivation_table(int *, short);
extern SdsDerivationEntry *unspecified_formal_derivation;
extern int unknown_formal_derivation_initialized;
int cxx_unknown_formal_derivation(void)
{
  SdsFunctionDescriptor *formals;
  SdsSymbol *formal_end;

  if ( !unknown_formal_derivation_initialized )
  {
    push_numbered_scope();
    ccm_create_internal_symbol((int *)&formals, 0, SDS_SYMBOL_FORMAL_LIST, 0);
    ccm_create_internal_symbol((int *)&formal_end, 0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    formal_end->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    formals->declaration_flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    formals->flags_and_parameter_count = 0x80000000u;
    allocate_derivation_table((int *)&unspecified_formal_derivation, 1);
    unspecified_formal_derivation->kind_or_flags = SDS_DERIVATION_FUNCTION;
    unspecified_formal_derivation->polymorphic_payload = (unsigned int)formals;
    unknown_formal_derivation_initialized = 1;
  }
  return (int)unspecified_formal_derivation;
}
