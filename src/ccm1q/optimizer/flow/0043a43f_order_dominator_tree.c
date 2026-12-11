/* 0043a43f order_dominator_tree (READ: phase "Finding Dominators": links the blocks through +84 and calls build_dom_branch) */
#include "ccm1q_raw.h"
extern SdsSourceFlowBlockCandidate *dominator_root_head __asm__("DAT_004bd6f0");
extern int dominator_root_tail __asm__("DAT_004b81c8");
extern int __cdecl build_dom_branch(SdsSourceFlowBlockCandidate *) __asm__("FUN_0043a5b6");
SdsSourceFlowBlockCandidate *__cdecl order_dominator_tree(int first_block) __asm__("FUN_0043a43f");

SdsSourceFlowBlockCandidate *__cdecl order_dominator_tree(int first_block)
{
  int root_block; // [esp+14h] [ebp-4h]
  int left_block; // [esp+14h] [ebp-4h]

  dominator_root_head = nullptr;
  for ( root_block = first_block; root_block; root_block = *(_DWORD *)root_block )
  {
    if ( !*(_DWORD *)(root_block + 96) || (*(_BYTE *)(root_block + 5) & 2) == 0 )
    {
      if ( dominator_root_head )
        *(_DWORD *)(dominator_root_tail + 84) = root_block;
      else
        dominator_root_head = (SdsSourceFlowBlockCandidate *)root_block;
      dominator_root_tail = root_block;
      *(_DWORD *)(root_block + 88) = 1;
      *(_DWORD *)(root_block + 84) = 0;
      *(_DWORD *)(root_block + 76) = 0;
      *(_DWORD *)(root_block + 80) = 0;
      if ( (*(_BYTE *)(root_block + 5) & 2) != 0 )
        build_dom_branch((SdsSourceFlowBlockCandidate *)root_block);
    }
  }
  for ( left_block = first_block; left_block; left_block = *(_DWORD *)left_block )
  {
    if ( !*(_DWORD *)(left_block + 88) )
    {
      if ( dominator_root_head )
        *(_DWORD *)(dominator_root_tail + 84) = left_block;
      else
        dominator_root_head = (SdsSourceFlowBlockCandidate *)left_block;
      dominator_root_tail = left_block;
      *(_DWORD *)(left_block + 88) = 1;
      *(_DWORD *)(left_block + 84) = 0;
      *(_DWORD *)(left_block + 76) = 0;
      *(_DWORD *)(left_block + 80) = 0;
      if ( (*(_BYTE *)(left_block + 5) & 2) != 0 )
        build_dom_branch((SdsSourceFlowBlockCandidate *)left_block);
    }
  }
  return dominator_root_head;
}
