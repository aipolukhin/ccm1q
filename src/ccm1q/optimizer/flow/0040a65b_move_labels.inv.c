/* Inverse of move_labels (0040a65b), from its code: unless the destination is none or the
   source itself: without a first action bb_aire (the source's pending jump labels put at
   the destination's head) and the walk from the source's head, else from that action;
   along it each label (kind 5) is unlinked (unlink_action: its own words kept), its
   symbol (+0x18) flagged 0x80000 (+8); with drop_user a class-20 symbol is flagged 8 and
   its action dropped (its next 0), another's +0x12 halfword 0; the kept ones chained in
   order (the first's previous 0) and put before the destination's head (no head: they
   are its list, its tail the last).  So a candidate before (the walked actions in order,
   the number of pending labels bb_aire put first, the destination's head before the
   call) is a member when the walk made again on it leaves the lists now: the other
   actions the source list's end in order, the kept labels the destination's first ones
   in order, then the pending ones (fresh labels: inv_bb_aire's shape), then the head
   before; the flags and halfwords so (inv_move_labels_member: 1, or 0).  The labels'
   places among the other actions are not kept: every interleaving of the two orders is
   a member.  inv_move_labels: the number of kept labels at most (the destination's first
   actions labels flagged so, *most). */
#include "ccm1q_raw.h"
#include "inverse.h"

#define KIND(action) (((const unsigned char *)(action))[21])

static int fresh_pending(const unsigned int *action)
{
  return KIND(action) == 5 && !action[3] && !action[4] && ((const unsigned char *)action)[20] == 4;
}

int inv_move_labels_member(const unsigned char *dest, const unsigned char *source, const unsigned int *from_action, int drop_user,
                           const unsigned int *const *before, int count, int pending, const unsigned int *dest_head_before)
{
  const unsigned int *at, *old_head, *last_kept = 0, *first_other = 0, *last_other = 0;
  int k;
  if ( !dest || source == dest )
  {
    const unsigned int *walk = from_action ? from_action : *(const unsigned int *const *)(source + 16);
    at = dest ? *(const unsigned int *const *)(dest + 16) : 0;
    for ( k = 0; k < count; ++k, walk = (const unsigned int *)walk[0] )
      if ( walk != before[k] )
        return 0;
    return !walk && !pending && (!dest || at == dest_head_before);
  }
  at = *(const unsigned int *const *)(dest + 16);
  if ( pending && (from_action || !(source[36] == 2 || source[36] == 7)) )
    return 0;
  if ( !from_action && (source[36] == 2 || source[36] == 7) && *(const unsigned int *)(source + 44) )
    return 0;
  if ( from_action && (!count || before[0] != from_action) )
    return 0;
  for ( k = 0; k < count; ++k )
  {
    const unsigned int *action = before[k];
    const unsigned char *label = (const unsigned char *)action[6];
    if ( KIND(action) != 5 )
    {
      /* the others: the source list's end, in order */
      if ( last_other && ((const unsigned int *)last_other[0] != action || (const unsigned int *)action[1] != last_other) )
        return 0;
      first_other = first_other ? first_other : action, last_other = action;
      continue;
    }
    if ( !(*(const unsigned int *)(label + 8) & 0x80000) )
      return 0;
    if ( drop_user && label[20] == 20 )
    {
      if ( !(*(const unsigned int *)(label + 8) & 8) || action[0] )
        return 0;
      continue;
    }
    if ( drop_user && *(const unsigned short *)(label + 18) )
      return 0;
    if ( at != action || (const unsigned int *)action[1] != last_kept )
      return 0;
    last_kept = action, at = (const unsigned int *)action[0];
  }
  /* the others: the source list's end (from its head when walked from it) */
  if ( first_other )
  {
    const unsigned int *previous = (const unsigned int *)first_other[1];
    if ( last_other[0] || *(const unsigned int *const *)(source + 20) != last_other )
      return 0;
    if ( previous ? (const unsigned int *)previous[0] != first_other : *(const unsigned int *const *)(source + 16) != first_other )
      return 0;
    if ( !from_action && previous )
      return 0;
  }
  else
  {
    const unsigned int *end = *(const unsigned int *const *)(source + 20);
    if ( !from_action ? *(const unsigned int *const *)(source + 16) || end : end && end[0] )
      return 0;
  }
  /* the destination: the kept ones (above), the pending ones bb_aire put first, the head
     before; the old head's previous the last kept (no old head: the tail) */
  old_head = at;
  for ( k = 0; k < pending; ++k, at = (const unsigned int *)at[0] )
    if ( !at || !fresh_pending(at) )
      return 0;
  if ( at != dest_head_before )
    return 0;
  if ( last_kept )
    return old_head ? (const unsigned int *)old_head[1] == last_kept : *(const unsigned int *const *)(dest + 20) == last_kept;
  return 1;
}

int inv_move_labels(const unsigned char *dest, int drop_user, int *most)
{
  const unsigned int *at;
  *most = 0;
  if ( !dest )
    return 1;
  for ( at = *(const unsigned int *const *)(dest + 16); at && KIND(at) == 5; at = (const unsigned int *)at[0], ++*most )
  {
    const unsigned char *label = (const unsigned char *)at[6];
    if ( !(*(const unsigned int *)(label + 8) & 0x80000) || (drop_user && (label[20] == 20 || *(const unsigned short *)(label + 18))) )
      break;
  }
  return 1;
}
