#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

SdsLoopRecord *allocate_natural_loop(void);
void add_member_listed(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char member_flags);
void dissolve_loop(SdsLoopRecord *parent, SdsLoopRecord *loop);
int has_unmarked_member(const SdsLoopRecord *loop);
int loops_share_entry(const SdsLoopRecord *first, const SdsLoopRecord *second);
int all_members_listed(const SdsLoopRecord *outer, const SdsLoopRecord *inner);
int is_mem_exit(int block_address);
void keep_deepest_block(SdsSourceFlowBlock *block, SdsLoopRecord *candidate);

void add_natural_loop(SdsSourceFlowBlock *header, SdsSourceFlowBlock *back_edge)
{
  SdsLoopRecord *loop = allocate_natural_loop();
  loop->entry_block = header;
  loop->entry_flags = back_edge == header ? SDS_LOOP_EDGE_TO_SELF : 0;
  loop->members = 0;
  loop_member_worklist = 0;
  header->flags |= SDS_BLOCK_MARKED_LOOP_MEMBER;
  add_member_listed(loop, back_edge, SDS_LOOP_BACK_EDGE_MEMBER);
  while (loop_member_worklist) {
    SdsSourceFlowBlock *block = loop_member_worklist;
    loop_member_worklist = block->worklist_next;
    for (SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next) {
      for (unsigned int index = 0; index < chunk->count; ++index)
        add_member_listed(loop, chunk->neighbors[index], 0);
    }
  }

  SdsLoopRecord *outer = header->innermost_loop;
  while (outer && loops_share_entry(outer, loop) && !all_members_listed(outer, loop)) {
    SdsLoopRecord *parent = outer->parent;
    if (has_unmarked_member(outer))
      dissolve_loop(loop, outer);
    else
      ++outer->depth;
    outer = parent;
  }
  while (outer && !all_members_listed(outer, loop))
    outer = outer->parent;

  SdsLoopRecord *siblings;
  loop->first_child = 0;
  if (outer) {
    loop->next_sibling = outer->first_child;
    outer->first_child = loop;
    loop->parent = outer;
    loop->depth = outer->depth + 1;
    siblings = loop;
  } else {
    if (loop_roots)
      last_natural_loop->next_sibling = loop;
    else
      loop_roots = loop;
    loop->next_sibling = 0;
    loop->parent = 0;
    loop->depth = 1;
    last_natural_loop = loop;
    siblings = loop_roots;
  }
  SdsLoopRecord *previous = 0;
  while (siblings && (siblings == loop || !loops_share_entry(loop, siblings))) {
    previous = siblings;
    siblings = siblings->next_sibling;
  }
  if (siblings) {
    SdsLoopRecord *after = siblings->next_sibling;
    if (previous)
      previous->next_sibling = after;
    else if (loop->depth == 1)
      loop_roots = after;
    else
      siblings->parent->first_child = after;
    if (last_natural_loop == siblings)
      last_natural_loop = previous;
    siblings->parent = loop;
    siblings->next_sibling = 0;
    loop->first_child = siblings;
  }

  if (is_mem_exit((int)header))
    loop->entry_flags |= SDS_LOOP_MEMBER_HAS_EXIT;
  for (SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next) {
    for (int index = 0; index < (int)chunk->count; ++index) {
      if (is_mem_exit((int)chunk->blocks[index]))
        chunk->flags[index] |= SDS_LOOP_MEMBER_HAS_EXIT;
    }
  }

  keep_deepest_block(header, loop);
  for (SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next) {
    for (int index = 0; index < (int)chunk->count; ++index)
      keep_deepest_block(chunk->blocks[index], loop);
  }
}
