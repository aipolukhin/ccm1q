/* Inverse of find_hashed_name (0041b997), from its code: the bucket DAT_004b73e8 of the
   string's hash (string_hash16) walked by +8: the first entry whose name (+0) is the
   string (strcmp) gives its halfword (+4), none 0.  The state is not changed, so the
   value is read by the same walk (inv_find_hashed_name_holds: 1 when it is the call's,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *name_buckets_hashed[16] __asm__("DAT_004b73e8");
int inv_find_hashed_name_holds(const char *string, short value)
{
  const unsigned int *entry;
  unsigned int sum = 0;
  const unsigned char *at;
  for ( at = (const unsigned char *)string; *at; ++at )
    sum += *at;
  for ( entry = name_buckets_hashed[sum & 15]; entry; entry = (const unsigned int *)entry[2] )
    if ( !strcmp((const char *)entry[0], string) )
      return value == *(const short *)(entry + 1);
  return value == 0;
}
