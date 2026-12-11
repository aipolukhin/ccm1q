/* Inverse of remove_code (0040a83e), from its code: with the block's code flag (0x10 at +4)
   along its actions from the given one (none: its head) each code action (kind 1-3,
   0x1a-0x1d) unlinked (unlink_action: its own words kept), its record's (+0xc) uses freed
   (clear_use_list: each pushed on the free list DAT_004b8794, the list 0), the others
   (4-0x15, 0x17-0x19, 0x1e) kept; another kind the template error; then the end kind
   (+0x24) and target (+0x28) 0 and the code flag again (bbc_hascode, the value).  So a
   candidate before (the flag, the walked actions in order, each removed record's uses in
   order) is a member when the walk made again on it leaves the list now (the kept actions
   its end in order, linked so), the removed records' lists 0 and the free list's first
   uses those in reverse (each use's own marks: inv_free_rewrite_use_member), the end kind
   and target 0, the flag and value read so (inv_remove_code_member: 1, or 0).  The removed
   actions' places among the kept ones are not kept: every interleaving is a member. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free_remove __asm__("DAT_004b8794");

static int code_kind(int k)
{
  return (k >= 1 && k <= 3) || (k >= 0x1a && k <= 0x1d);
}

static int kept_kind(int k)
{
  return (k >= 4 && k <= 0x15) || (k >= 0x17 && k <= 0x19) || k == 0x1e;
}

int inv_remove_code_member(const unsigned char *block, const unsigned int *from_action, int had_code, const unsigned int *const *before, int count,
                           const unsigned int *const *uses, const int *use_counts, int value)
{
  const unsigned int *first_kept = 0, *last_kept = 0, *at = rewrite_use_free_remove;
  int k, u = 0, removed = 0, total = 0;
  if ( block[36] || *(const unsigned int *)(block + 40) || inv_bbc_hascode_holds(block, value) != 1 )
    return 0;
  if ( !had_code )
    return !count;
  if ( from_action && (!count || before[0] != from_action) )
    return 0;
  for ( k = 0; k < count; ++k )
  {
    const unsigned int *action = before[k];
    int kind = ((const unsigned char *)action)[21];
    if ( kept_kind(kind) )
    {
      if ( last_kept && ((const unsigned int *)last_kept[0] != action || (const unsigned int *)action[1] != last_kept) )
        return 0;
      first_kept = first_kept ? first_kept : action, last_kept = action;
      continue;
    }
    if ( !code_kind(kind) )
      return 0;
    if ( action[3] )
    {
      if ( ((const unsigned int *)action[3])[7] )
        return 0;
      total += use_counts[removed++];
    }
  }
  /* the kept ones: the list's end (from its head when walked from it) */
  if ( last_kept && (last_kept[0] || *(const unsigned int *const *)(block + 20) != last_kept) )
    return 0;
  if ( first_kept && (first_kept[1] ? (const unsigned int *)((const unsigned int *)first_kept[1])[0] != first_kept : *(const unsigned int *const *)(block + 16) != first_kept) )
    return 0;
  if ( !first_kept && (!from_action ? *(const unsigned int *const *)(block + 16) || *(const unsigned int *const *)(block + 20) : 0) )
    return 0;
  if ( first_kept && !from_action && first_kept[1] )
    return 0;
  /* the uses: the free list's first, the last freed first */
  for ( u = total - 1; u >= 0; --u, at = (const unsigned int *)at[0] )
    if ( !at || at != uses[u] )
      return 0;
  return 1;
}
