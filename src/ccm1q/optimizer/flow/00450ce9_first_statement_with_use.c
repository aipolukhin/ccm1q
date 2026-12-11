/* 00450ce9 first_statement_with_use (READ: the first statement with a rewrite use of an identity) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
SdsSourceStatementCandidate *__cdecl first_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity) __asm__("FUN_00450ce9");

SdsSourceStatementCandidate *__cdecl first_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity)
{
  SdsSourceStatementCandidate *context_handle; // [esp+10h] [ebp-4h]

  for ( context_handle = block->statement_head_18;
        context_handle && !find_rewrite_use(context_handle, owner_identity, 0);
        context_handle = context_handle->next_04 )
  {
    ;
  }
  return context_handle;
}
