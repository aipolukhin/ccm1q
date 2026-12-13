#include "compiler_abi.h"
#include "dominator_links.h"
#include "ir_action_codes.h"

int build_dom_branch(SdsSourceFlowBlock *root);

static void add_dominator_root(SdsSourceFlowBlock *block)
{
  if ( dominator_root_head )
    dominator_root_tail->next_dominator_sibling = block;
  else
    dominator_root_head = block;
  dominator_root_tail = block;
  block->dominator_depth = 1;
  block->next_dominator_sibling = 0;
  block->immediate_dominator = 0;
  block->first_dominator_child = 0;
  if ( block->flags & SDS_BLOCK_REACHABLE )
    build_dom_branch(block);
}

SdsSourceFlowBlock *order_dominator_tree(SdsSourceFlowBlock *first_block)
{
  dominator_root_head = 0;
  for ( SdsSourceFlowBlock *block = first_block; block; block = block->next )
  {
    if ( !block->neighbor_chunks || !(block->flags & SDS_BLOCK_REACHABLE) )
      add_dominator_root(block);
  }
  for ( SdsSourceFlowBlock *block = first_block; block; block = block->next )
  {
    if ( !block->dominator_depth )
      add_dominator_root(block);
  }
  return dominator_root_head;
}
