/* 00461c24 clear_use_list (READ: the list at +0x1c of an action's +0x0c record freed (00461c73)) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl free_rewrite_use(SdsSourceRewriteUseCandidate *use) __asm__("FUN_00461c73");
int __cdecl clear_use_list(int context_address) __asm__("FUN_00461c24");

int __cdecl clear_use_list(int context_address)
{
  SdsSourceRewriteUseCandidate **use_head = (SdsSourceRewriteUseCandidate **)(context_address + 28);
  SdsSourceRewriteUseCandidate *use; // [esp+Ch] [ebp-8h]
  SdsSourceRewriteUseCandidate *following_use; // [esp+10h] [ebp-4h]

  for ( use = *use_head; use; use = following_use )
  {
    following_use = use->next;
    free_rewrite_use(use);
  }
  *use_head = nullptr;
  return context_address;
}
