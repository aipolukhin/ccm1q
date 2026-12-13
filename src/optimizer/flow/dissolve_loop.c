#include "compiler_abi.h"
#include "flow_lists.h"

void take_and_add_member(SdsLoopRecord *loop, SdsSourceFlowBlock *block,
                         unsigned char flags, const SdsLoopRecord *removed_loop);
void decrement_tree_counts(SdsLoopRecord *first);

void dissolve_loop(SdsLoopRecord *parent, SdsLoopRecord *loop)
{
  take_and_add_member(parent, loop->entry_block, loop->entry_flags, loop);
  for ( SdsLoopMembers *members = loop->members; members; members = members->next )
    for ( unsigned int index = 0; index < members->count; ++index )
      take_and_add_member(parent, members->blocks[index], members->flags[index], loop);

  decrement_tree_counts(loop->first_child);
  SdsLoopRecord *last_child = loop->first_child;
  while ( last_child && last_child->next_sibling )
    last_child = last_child->next_sibling;
  if ( last_child )
  {
    last_child->next_sibling = loop->next_sibling;
    last_child->parent = loop->parent;
    loop->next_sibling = loop->first_child;
    if ( last_natural_loop == loop )
      last_natural_loop = last_child;
  }

  SdsLoopRecord **head = loop->depth == 1 ? &loop_roots : &loop->parent->first_child;
  SdsLoopRecord *predecessor = 0;
  SdsLoopRecord *sibling = *head;
  while ( sibling != loop )
  {
    predecessor = sibling;
    sibling = sibling->next_sibling;
  }
  if ( predecessor )
    predecessor->next_sibling = loop->next_sibling;
  else
    *head = loop->next_sibling;

  if ( last_natural_loop == loop )
    last_natural_loop = predecessor;
}
