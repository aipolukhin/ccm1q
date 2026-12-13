#include "compiler_abi.h"
#include "flow_lists.h"

int take_and_add_member(int loop, int block, char member_flags, unsigned int *head_membership);
void decrement_tree_counts(unsigned int *);
extern SdsLoopRecord *last_natural_loop;
extern SdsLoopRecord *loop_roots;

void dissolve_loop(SdsLoopRecord *parent, SdsLoopRecord *loop)
{
  take_and_add_member((int)parent, (int)loop->entry_block, loop->entry_flags, (unsigned int *)loop);
  for ( SdsLoopMembers *members = loop->members; members; members = members->next )
    for ( unsigned int index = 0; index < members->count; ++index )
      take_and_add_member((int)parent, (int)members->blocks[index], members->flags[index], (unsigned int *)loop);

  decrement_tree_counts((unsigned int *)loop->first_child);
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

  SdsLoopRecord **head = loop->pending_count == 1 ? &loop_roots : &loop->parent->first_child;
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
