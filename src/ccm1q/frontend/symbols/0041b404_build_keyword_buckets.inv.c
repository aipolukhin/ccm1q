/* Inverse of build_keyword_buckets (0041b404), from its code: the 16 keyword_buckets
   cleared; each entry of keyword_table (12 bytes: the name, a word whose high half has the
   flags, the link) up to the one without a name taken when its flag 1, its flag 2 with the
   mode 0, or its flag 4 under opt_50_dialect: put at the head of the bucket string_hash16
   gives for its name (its link the bucket's head); the value the end entry.  So for a mode
   the buckets hold the taken entries, each in the bucket of its name's hash (string_hash16's
   inverse), the later first; the links of the others any.  The modes are 0 and the others
   (inv_build_keyword_buckets: 1 with the modes listed in a value set, 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *keyword_buckets_build[16] __asm__("DAT_004b73e8");
extern unsigned int keyword_table_build[] __asm__("PTR_DAT_004a3ac8");
extern char opt_50_dialect_build __asm__("DAT_004be690");

static int taken(const unsigned int *entry, int mode)
{
  unsigned int flags = entry[1] >> 16;
  return (flags & 1) || ((flags & 2) && !mode) || ((flags & 4) && opt_50_dialect_build);
}

static int buckets_hold(int mode, int entries)
{
  int k, count = 0, wanted = 0, n;
  const unsigned int *e, *previous;
  for ( n = 0; n < entries; ++n )
    wanted += taken(&keyword_table_build[3 * n], mode);
  for ( k = 0; k < 16; ++k )
    for ( previous = 0, e = keyword_buckets_build[k]; e; previous = e, e = (const unsigned int *)e[2] )
    {
      if ( ++count > wanted || e < keyword_table_build || e >= keyword_table_build + 3 * entries || (e - keyword_table_build) % 3
           || !taken(e, mode) || !inv_string_hash16_holds((const unsigned char *)e[0], k) || (previous && e >= previous) )
        return 0;
    }
  return count == wanted;
}

int inv_build_keyword_buckets(const unsigned int *value, InvValueSet *modes)
{
  int entries, zero, other;
  for ( entries = 0; keyword_table_build[3 * entries]; ++entries )
    ;
  modes->count = 0, modes->except = 0;
  if ( value != &keyword_table_build[3 * entries] )
    return 0;
  zero = buckets_hold(0, entries), other = buckets_hold(1, entries);
  if ( zero && other )
    modes->except = 1;   /* (every mode) */
  else if ( zero )
    modes->value[modes->count++] = 0;
  else if ( other )
    modes->except = 1, modes->value[modes->count++] = 0;
  return zero || other;
}
