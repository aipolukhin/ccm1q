#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
SdsSourceStatement *__cdecl last_statement_with_use(SdsSourceFlowBlock *block, void *owner_identity);

SdsSourceStatement *__cdecl last_statement_with_use(SdsSourceFlowBlock *block, void *owner_identity)
{
  SdsSourceStatement *context_handle;

  for ( context_handle = block->statement_tail;
        context_handle && !find_rewrite_use(context_handle, owner_identity, 0);
        context_handle = context_handle->previous )
  {
    ;
  }
  return context_handle;
}
