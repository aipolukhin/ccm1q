#include "compiler_abi.h"
extern SdsSourceFlowBlock *dominator_root_head;
extern int dominator_root_tail;
extern int __cdecl build_dom_branch(SdsSourceFlowBlock *);
SdsSourceFlowBlock *__cdecl order_dominator_tree(int first_block);

SdsSourceFlowBlock *__cdecl order_dominator_tree(int first_block)
{
  int root_block;
  int left_block;

  dominator_root_head = 0;
  for ( root_block = first_block; root_block; root_block = *(unsigned int *)root_block )
  {
    if ( !*(unsigned int *)(root_block + 96) || (*(unsigned char *)(root_block + 5) & 2) == 0 )
    {
      if ( dominator_root_head )
        *(unsigned int *)(dominator_root_tail + 84) = root_block;
      else
        dominator_root_head = (SdsSourceFlowBlock *)root_block;
      dominator_root_tail = root_block;
      *(unsigned int *)(root_block + 88) = 1;
      *(unsigned int *)(root_block + 84) = 0;
      *(unsigned int *)(root_block + 76) = 0;
      *(unsigned int *)(root_block + 80) = 0;
      if ( (*(unsigned char *)(root_block + 5) & 2) != 0 )
        build_dom_branch((SdsSourceFlowBlock *)root_block);
    }
  }
  for ( left_block = first_block; left_block; left_block = *(unsigned int *)left_block )
  {
    if ( !*(unsigned int *)(left_block + 88) )
    {
      if ( dominator_root_head )
        *(unsigned int *)(dominator_root_tail + 84) = left_block;
      else
        dominator_root_head = (SdsSourceFlowBlock *)left_block;
      dominator_root_tail = left_block;
      *(unsigned int *)(left_block + 88) = 1;
      *(unsigned int *)(left_block + 84) = 0;
      *(unsigned int *)(left_block + 76) = 0;
      *(unsigned int *)(left_block + 80) = 0;
      if ( (*(unsigned char *)(left_block + 5) & 2) != 0 )
        build_dom_branch((SdsSourceFlowBlock *)left_block);
    }
  }
  return dominator_root_head;
}
