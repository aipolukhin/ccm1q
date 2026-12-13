#include "compiler_abi.h"
extern SdsSourceRewriteUse *__cdecl free_rewrite_use(SdsSourceRewriteUse *use);
int __cdecl clear_use_list(int context_address);

int __cdecl clear_use_list(int context_address)
{
  SdsSourceRewriteUse **use_head = (SdsSourceRewriteUse **)(context_address + 28);
  SdsSourceRewriteUse *use;
  SdsSourceRewriteUse *following_use;

  for ( use = *use_head; use; use = following_use )
  {
    following_use = use->next;
    free_rewrite_use(use);
  }
  *use_head = 0;
  return context_address;
}
