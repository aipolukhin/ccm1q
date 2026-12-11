/* Inverse of build_dom_branch (0043a5b6), from its code: by the block's branch kind
   (+0x24) its successors attached in order (attach_dom_block of the block and each): 0
   none, the value 0; 1 the next block (word 0) when there is one, the value its, else the
   block; 2, 4, 6 and 7 the target (+0x28), the value its; 3 the next and the target, the
   value the target's; 5 the target and then the table's (+0x34) targets (its +4 chunks,
   by word 0: count +4, the targets at the odd words from +0xc), the value 0; another
   kind the template error.  The calls write only the tree words (+0x4c..+0x58) and the
   tail, never the branch words read.  So a call with its direct calls (the records one
   deeper until one not deeper) is a member when they are the attaches of the block and
   its successors in that order and the value the rule's (inv_build_dom_branch_member: 1,
   or 0; -1 unmodelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

static const InvDomCall *trace;
static int trace_count, cursor, base_depth;

/* the next direct call: deeper ones skipped, none past one not deeper */
static const InvDomCall *next_child(void)
{
  while ( cursor < trace_count && trace[cursor].depth > base_depth + 1 )
    ++cursor;
  return cursor < trace_count && trace[cursor].depth == base_depth + 1 ? &trace[cursor++] : 0;
}

static const InvDomCall *attached(const unsigned int *block, unsigned int target)
{
  const InvDomCall *c = next_child();
  return c && c->kind == INV_DOM_PLACE && c->a == block && (unsigned int)c->b == target ? c : 0;
}

int inv_build_dom_branch_member(const InvDomCall *calls, int count, int at)
{
  const InvDomCall *call = &calls[at], *c;
  const unsigned int *block = call->a, *chunk;
  unsigned int value = 0, k;
  if ( call->kind != INV_DOM_BUILD )
    return -1;
  trace = calls, trace_count = count, cursor = at + 1, base_depth = call->depth;
  switch ( block[9] )
  {
    case 0:
      break;
    case 1:
      value = (unsigned int)block;
      if ( block[0] )
      {
        if ( !(c = attached(block, block[0])) )
          return 0;
        value = c->value;
      }
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      if ( !(c = attached(block, block[10])) )
        return 0;
      value = c->value;
      break;
    case 3:
      if ( !attached(block, block[0]) || !(c = attached(block, block[10])) )
        return 0;
      value = c->value;
      break;
    case 5:
      if ( !attached(block, block[10]) )
        return 0;
      for ( chunk = (const unsigned int *)((const unsigned int *)block[13])[1]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( k = 0; k < chunk[1]; ++k )
          if ( !attached(block, chunk[2 * k + 3]) )
            return 0;
      break;
    default:
      return -1;
  }
  return !next_child() && call->value == value;
}
