/* Inverse of redirect_tail (0047dae9), from its code: the block taken off its successor's
   predecessors (sub_pred: of its next for end kind 1, else of its target, that one also a
   predecessor less: add_predecessors -1); its code from the merge action removed
   (remove_code: with its code flag, code kinds unlinked, their records' uses freed; its end
   kind and target 0), its labels from the merge action moved to the branch block's head
   (move_labels, keeping the others); then a jump (end kind 2) to the branch block
   (set_jump_target: the branch one predecessor more), the block the branch's predecessor
   (add_predecessor), its code flag again (bbc_hascode), its next's flag 0x20000 (+4); the
   value its next.  So a candidate before (the end kind, the target, the two counts, the
   predecessor slot sub_pred took, the code flag, the actions from the merge action with
   the removed records' uses, the branch's head) is a member when the walk made again on it
   leaves the state now: the kept actions the block list's end in order, the labels the
   branch's first actions in order then its head before, the removed records' lists 0 and
   the free list's first uses those in reverse, the counts so, the jump, the flags; the
   value the next (inv_redirect_tail_member: 1, or 0).  The labels' and removed actions'
   places among the kept ones are not kept: every interleaving is a member. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free_redirect __asm__("DAT_004b8794");

static int code_kind(int k)
{
  return (k >= 1 && k <= 3) || (k >= 0x1a && k <= 0x1d);
}

int inv_redirect_tail_member(const unsigned int *block, const unsigned int *merge, const unsigned int *branch, const unsigned int *value, const InvRedirectTail *before)
{
  const unsigned int *next = (const unsigned int *)block[0], *successor = before->marker == 1 ? next : before->target;
  const unsigned int *first_kept = 0, *last_kept = 0, *at = (const unsigned int *)branch[4], *previous = 0, *free_at = rewrite_use_free_redirect;
  int k, removed = 0, total = 0, branch_delta = 1;
  if ( value != next || !next || !(next[1] & 0x20000) || ((const unsigned char *)block)[36] != 2 || (const unsigned int *)block[10] != branch )
    return 0;
  if ( !before->count || before->actions[0] != merge )
    return 0;
  /* the predecessor slot, the counts */
  if ( successor && inv_sub_pred_member((const unsigned char *)successor, before->pred_chunk, before->pred_slot, (unsigned int)block) != 1 )
    return 0;
  if ( before->marker != 1 && before->target )
  {
    if ( before->target == branch )
      branch_delta = 0;
    else if ( (int)before->target[2] != before->target_count - 1 )
      return 0;
  }
  if ( (int)branch[2] != before->branch_count + branch_delta || !inv_add_predecessor((const unsigned char *)branch, (unsigned int)block) )
    return 0;
  if ( inv_bbc_hascode_holds((const unsigned char *)block, (block[1] & 0x10) != 0) != 1 )
    return 0;
  /* the actions from the merge action: labels to the branch, code removed (with the flag),
     the others kept */
  for ( k = 0; k < before->count; ++k )
  {
    const unsigned int *action = before->actions[k];
    int kind = ((const unsigned char *)action)[21];
    if ( kind == 5 )
    {
      if ( !(((const unsigned int *)action[6])[2] & 0x80000) || at != action || (const unsigned int *)action[1] != previous )
        return 0;
      previous = action, at = (const unsigned int *)action[0];
      continue;
    }
    if ( before->had_code && code_kind(kind) )
    {
      if ( action[3] )
      {
        if ( ((const unsigned int *)action[3])[7] )
          return 0;
        total += before->use_counts[removed++];
      }
      continue;
    }
    if ( last_kept && ((const unsigned int *)last_kept[0] != action || (const unsigned int *)action[1] != last_kept) )
      return 0;
    first_kept = first_kept ? first_kept : action, last_kept = action;
  }
  if ( at != before->branch_head || (previous && (at ? (const unsigned int *)at[1] != previous : (const unsigned int *)branch[5] != previous)) )
    return 0;
  if ( last_kept && (last_kept[0] || (const unsigned int *)block[5] != last_kept) )
    return 0;
  if ( first_kept && (first_kept[1] ? (const unsigned int *)((const unsigned int *)first_kept[1])[0] != first_kept : (const unsigned int *)block[4] != first_kept) )
    return 0;
  if ( !first_kept && block[5] && ((const unsigned int *)block[5])[0] )
    return 0;
  /* the uses: the free list's first, the last freed first */
  for ( k = total - 1; k >= 0; --k, free_at = (const unsigned int *)free_at[0] )
    if ( !free_at || free_at != before->uses[k] )
      return 0;
  return 1;
}
