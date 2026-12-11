/* 00461805 find_rewrite_use (READ: the handle's rewrite use of an owner identity, made when missing and asked) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl new_rewrite_use() __asm__("FUN_004618af");
SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");

SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing)
{
  SdsSourceRewriteUseCandidate *rewrite_use; // [esp+Ch] [ebp-8h]

  for ( rewrite_use = *((SdsSourceRewriteUseCandidate **)context_handle + 7);
        rewrite_use && (rewrite_use->polymorphic_0c || rewrite_use->owner_identity_10 != owner_identity);
        rewrite_use = rewrite_use->next )
  {
    ;
  }
  if ( create_if_missing && !rewrite_use )
  {
    rewrite_use = new_rewrite_use();
    rewrite_use->owner_identity_10 = owner_identity;
    rewrite_use->next = *((struct SdsSourceRewriteUseCandidate **)context_handle + 7);
    rewrite_use->context_handle_04 = context_handle;
    *((_DWORD *)context_handle + 7) = rewrite_use;
  }
  return rewrite_use;
}
