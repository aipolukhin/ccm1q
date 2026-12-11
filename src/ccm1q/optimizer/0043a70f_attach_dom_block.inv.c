/* Inverse of attach_dom_block (0043a70f), from its code: a second block already placed
   (+0x58 nonzero) left as it is, the value the second; else the first and its ancestors
   (+0x4c) walked to the first one dominating the second (block_in_relation): found, the
   second its child (+0x58 its +0x58 plus one, +0x4c it, +0x54 its children before
   (+0x50), +0x50 none) pushed on its children; none, a new root (+0x58 1, +0x4c, +0x54 and
   +0x50 none) appended after the tail (DAT_004b81c8's +0x54, the tail it); then the value
   build_dom_branch's of it.  Its writes come before that one call, so the state they leave
   is the call's state at entry; the ancestors walked were placed before and keep their
   words.  So a call with the second's words at entry and exit, the tail, the first's
   ancestor chain (block, +0x4c, +0x50, +0x58 each) and its direct calls (the records one
   deeper until one not deeper: a build_dom_branch with its entry words, the tail, the
   parent's +0x50 and the old tail's +0x54) is a member when the code run on them gives
   them (inv_attach_dom_block_member: 1, or 0; -1 unmodelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_attach_dom_block_member(const InvDomCall *calls, int count, int at, const unsigned int *chain)
{
  const InvDomCall *call = &calls[at], *child = 0;
  const unsigned int *second = call->b, *entry = chain + 4 * call->chain_at, *found = 0;
  unsigned int expect[4] = {0, 0, 0, 1};
  int k, children = 0;
  if ( call->kind != INV_DOM_PLACE )
    return -1;
  for ( k = at + 1; k < count && calls[k].depth > call->depth; ++k )
    if ( calls[k].depth == call->depth + 1 )
      child = &calls[k], ++children;
  if ( call->before[3] )
    return !children && call->value == (unsigned int)second && !memcmp(call->after, call->before, sizeof(call->before));
  /* the chain as the walk reads it: the first, each one's +0x4c the next, the last's none */
  if ( !call->chain_count || entry[0] != (unsigned int)call->a )
    return -1;
  for ( k = 0; k < call->chain_count; ++k )
    if ( entry[4 * k + 1] != (k + 1 < call->chain_count ? entry[4 * (k + 1)] : 0) )
      return -1;
  for ( k = 0; k < call->chain_count && !found; ++k )
  {
    int related = inv_block_in_relation_holds((const unsigned int *)entry[4 * k], second, 1);
    if ( related < 0 )
      return -1;
    if ( related )
      found = entry + 4 * k;
  }
  if ( found )
    expect[0] = found[0], expect[2] = found[2], expect[3] = found[3] + 1;
  if ( children != 1 || child->kind != INV_DOM_BUILD || child->a != second || memcmp(child->before, expect, sizeof(expect)) || call->value != child->value )
    return 0;
  if ( found )
    return child->link == (unsigned int)second && child->tail == call->tail;
  return child->tail == (unsigned int)second && child->tail_next == (unsigned int)second;
}
