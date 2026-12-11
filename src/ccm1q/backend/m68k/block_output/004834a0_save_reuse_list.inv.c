/* Inverse of save_reuse_list (004834a0), from its code: (opt_64 "; cpytrklist()") the reuse
   list (DAT_004bb8a8) copied onto an empty head (copy_reuse_list: each entry's copy pushed,
   reuse_list_push), an 8-byte snapshot (allocate_block8) holding the copy's head and the
   reference count 1; the snapshot the value.  So a snapshot gives: its count 1, its list
   the reuse list's copies in reverse order (their words +8..+0x13), linked both ways from
   an empty head (the first's previous 0, the last's next 0).  The number of copies, or -1
   when the snapshot is not one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *reuse_entries_save __asm__("DAT_004bb8a8");

int inv_save_reuse_list(const unsigned int *snapshot)
{
  static const unsigned int *sources[4096];
  const unsigned int *source, *at, *previous = 0;
  int n = 0, k;
  if ( snapshot[1] != 1 )
    return -1;
  for ( source = reuse_entries_save; source; source = (const unsigned int *)*source )
    if ( n == 4096 )
      return -1;
    else
      sources[n++] = source;
  for ( k = 0, at = (const unsigned int *)snapshot[0]; k < n; ++k, previous = at, at = (const unsigned int *)at[0] )
    if ( !at || at[1] != (unsigned int)previous || memcmp(at + 2, sources[n - 1 - k] + 2, 12) )
      return -1;
  return at ? -1 : n;
}
