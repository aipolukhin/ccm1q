/* Inverse of keep_drop_region (00466712), from its code: at the two positions of the
   stream the region's markers are overwritten with ".-+" and ".--" (the position kept).
   So the stream before has the begin and end markers back there (1), when it has the kept
   ones (else 0); inv_keep_drop_region_places gives every place of each kept marker (memmem),
   any pair a preimage. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char kept_begin_marker[3] __asm__("DAT_004ab8f0");
extern char kept_end_marker[3] __asm__("DAT_004ab8f4");
extern char begin_marker_kept[4] __asm__("DAT_004ab8e8");
extern char end_marker_kept[4] __asm__("DAT_004ab8ec");
void *memmem(const void *haystack, unsigned int haystack_length, const void *needle, unsigned int needle_length);

int inv_keep_drop_region(char *stream, int length, int before_position, int after_position)
{
  unsigned int b = strlen(kept_begin_marker), e = strlen(kept_end_marker);
  if ( before_position < 0 || after_position < 0 || before_position + (int)b > length || after_position + (int)e > length
       || memcmp(stream + before_position, kept_begin_marker, b) || memcmp(stream + after_position, kept_end_marker, e) )
    return 0;
  memcpy(stream + after_position, end_marker_kept, e);
  memcpy(stream + before_position, begin_marker_kept, b);
  return 1;
}

static int places(const char *stream, int length, const char *marker, int *at, int max)
{
  unsigned int m = strlen(marker);
  const char *p = stream, *found;
  int n = 0;
  while ( n < max && (found = memmem(p, (unsigned int)(stream + length - p), marker, m)) )
    at[n++] = (int)(found - stream), p = found + 1;
  return n;
}

int inv_keep_drop_region_places(const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max)
{
  *before_count = places(stream, length, kept_begin_marker, befores, max);
  *after_count = places(stream, length, kept_end_marker, afters, max);
  return *before_count * *after_count;
}
