/* Lazily creates the derivation and formal descriptor used when a call has no resolved prototype. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern short push_numbered_scope();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern void advance_counter();
extern int *__cdecl allocate_derivation_table(int *, short);
extern int ccm1q_ref_derivation_table_out;
extern int unknown_formal_derivation_initialized;
int cxx_unknown_formal_derivation(void);

int cxx_unknown_formal_derivation(void)
{
  int formal_derivation;
  int first_formal;
  int end_formal;

  if ( !unknown_formal_derivation_initialized )
  {
    push_numbered_scope();
    ccm_create_internal_symbol(&first_formal, 0, SDS_SYMBOL_FORMAL_LIST, 0);
    ccm_create_internal_symbol(&end_formal, 0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    *(unsigned int *)(end_formal + 8) |= 8u;
    *(unsigned int *)(first_formal + 8) |= 8u;
    *(unsigned int *)(first_formal + 4) = 0x80000000;
    allocate_derivation_table(&ccm1q_ref_derivation_table_out, 1);
    formal_derivation = ccm1q_ref_derivation_table_out;
    *(unsigned int *)ccm1q_ref_derivation_table_out = 2;
    *(unsigned int *)(formal_derivation + 4) = first_formal;
    unknown_formal_derivation_initialized = 1;
  }
  return ccm1q_ref_derivation_table_out;
}
