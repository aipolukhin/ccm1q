#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl new_rewrite_use();
SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);

SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing)
{
  SdsSourceRewriteUse *rewrite_use;

  for ( rewrite_use = *((SdsSourceRewriteUse **)context_handle + 7);
        rewrite_use && (rewrite_use->alias_class || rewrite_use->owner_identity != owner_identity);
        rewrite_use = rewrite_use->next )
  {
    ;
  }
  if ( create_if_missing && !rewrite_use )
  {
    rewrite_use = new_rewrite_use();
    rewrite_use->owner_identity = owner_identity;
    rewrite_use->next = *((struct SdsSourceRewriteUse **)context_handle + 7);
    rewrite_use->context_handle = context_handle;
    *((unsigned int *)context_handle + 7) = rewrite_use;
  }
  return rewrite_use;
}
