/* 00450d49 last_statement_with_use (READ: the last statement with a rewrite use of an identity) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
SdsSourceStatementCandidate *__cdecl last_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity) __asm__("FUN_00450d49");

SdsSourceStatementCandidate *__cdecl last_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity)
{
  SdsSourceStatementCandidate *context_handle; // [esp+10h] [ebp-4h]

  for ( context_handle = block->last_statement_or_phase_pointer_1c;
        context_handle && !find_rewrite_use(context_handle, owner_identity, 0);
        context_handle = context_handle->previous_08 )
  {
    ;
  }
  return context_handle;
}
