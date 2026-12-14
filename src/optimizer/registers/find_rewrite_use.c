#include "compiler_abi.h"

SdsSourceRewriteUse *new_rewrite_use(void);
SdsSourceRewriteUse *find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing)
{
  SdsSourceStatement *context = context_handle;
  SdsSourceRewriteUse *rewrite_use;

  for ( rewrite_use = context->first_use;
        rewrite_use && (rewrite_use->alias_class || rewrite_use->owner_identity != owner_identity);
        rewrite_use = rewrite_use->next )
  {
    ;
  }
  if ( create_if_missing && !rewrite_use )
  {
    rewrite_use = new_rewrite_use();
    rewrite_use->owner_identity = owner_identity;
    rewrite_use->next = context->first_use;
    rewrite_use->context_handle = context_handle;
    context->first_use = rewrite_use;
  }
  return rewrite_use;
}
