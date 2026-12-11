/* Inverse of remove_tail_recursion (004415c0), from its code: over the blocks (by their
   first word), each counting the poll counter: a return exit (4) of a tree (+0x30; none: the
   block's last action with a tree (from +0x14 by +4, +0x0c set) when it is an expression
   action (1), its tree +0x18) that is a call (class flag 2), not in the first block, which
   opt_recur takes: the tree dropped (that action made 20, or +0x30 cleared), the exit made a
   jump (2) to the first block (set_jump_target of its first word; bbc_hascode); else the exit
   jumps to the exit block (set_jump_target), an exit 4 without its own tree made 2; an exit 6
   jumps to the exit block too; the others unchanged.  So the blocks after and the trace give
   each block's exit kind and tree before, the action rewritten and the calls' count
   (inv_remove_tail_recursion_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_tail[98] __asm__("DAT_004bd5a0");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_remove_tail_recursion_member(const void *block_list, const void *exit_target, const InvDriverCall *calls, int count, InvTailEntry *entries, int max,
                                     int *entry_count, unsigned int *visits)
{
  const unsigned int *first = block_list, *block;
  InvTailEntry *e;
  int k = 0, kind;
  *entry_count = 0, *visits = 0;
  for ( block = first; block; block = (const unsigned int *)block[0] )
  {
    if ( *entry_count >= max )
      return 0;
    e = &entries[(*entry_count)++], ++*visits;
    kind = ((const unsigned char *)block)[36];
    e->block = (unsigned int)block, e->kind_before = kind, e->tree_before = block[12], e->action = 0;
    if ( record_is(calls, count, k, INV_DRIVER_OPT_RECUR, (unsigned int)block) )   /* (a return exit with a call) */
    {
      unsigned int tree = calls[k].c, action = calls[k].b;
      if ( block == first || !(backend_opcode_class_flags_tail[(signed char)((const InvNode *)tree)->opcode_0a] & 2) )
        return 0;
      e->kind_before = 4;
      if ( calls[k++].value )
      {
        if ( kind != 2 || block[12] )
          return 0;
        if ( action && ((const unsigned char *)action)[21] == 20 && *(const unsigned int *)(action + 24) == tree )
          e->tree_before = 0, e->action = action;   /* (the action's tree: the action was 1, made 20) */
        else
          e->tree_before = tree;   /* (the exit's tree, cleared) */
        if ( !record_is(calls, count, k, INV_DRIVER_JUMP_TARGET, (unsigned int)block) || calls[k].b != first[0]
             || !record_is(calls, count, k + 1, INV_DRIVER_HASCODE, (unsigned int)block) )
          return 0;
        k += 2;
        continue;
      }
      if ( !record_is(calls, count, k, INV_DRIVER_JUMP_TARGET, (unsigned int)block) || calls[k].b != (unsigned int)exit_target )
        return 0;
      ++k;
      if ( kind != (block[12] ? 4 : 2) )
        return 0;
      continue;
    }
    if ( record_is(calls, count, k, INV_DRIVER_JUMP_TARGET, (unsigned int)block) )   /* (an exit 4 or 6) */
    {
      if ( calls[k++].b != (unsigned int)exit_target )
        return 0;
      if ( kind == 2 && !block[12] )
        e->kind_before = 4;   /* (an exit 4 without its own tree made 2) */
      else if ( kind != 4 && kind != 6 )
        return 0;
      continue;
    }
    if ( kind == 4 || kind == 6 )
      return 0;   /* (they always jump) */
  }
  return k == count;
}
