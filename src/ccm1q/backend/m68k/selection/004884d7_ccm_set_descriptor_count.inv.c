/* Inverse of ccm_set_descriptor_count (004884d7), from its code: when the count applies
   (no flag 2, or a count): with flag 2 the word stays (a mismatch reported, diagnostics),
   without it the count is cleared; when it does not (flag 2, no count): a requested count
   1..0x7fff goes in, else flag 2 and the count are cleared.  So the word after and the
   requested count give the words before: up to four ways (care, bits) — their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_set_descriptor_count(unsigned int word_after, int requested_count, InvDescriptorCountWay *ways)
{
  unsigned int count = word_after & 0x1fffc, flag = word_after & 2, kept = 0xfffe0003u & ~2u;
  int n = 0;
  if ( flag && count )   /* the word as it was (a count with flag 2) */
    ways[n].care = 0xffffffffu, ways[n].bits = word_after, ways[n].diagnostic = (int)(count >> 2) != requested_count, ++n;
  if ( !flag && !count )   /* no flag 2: the count cleared (any before) */
    ways[n].care = kept | 2, ways[n].bits = word_after & (kept | 2), ways[n].diagnostic = 0, ++n;
  if ( flag && requested_count && requested_count <= 0x7fff && (int)(count >> 2) == requested_count )
    ways[n].care = 0xffffffffu, ways[n].bits = word_after & ~0x1fffcu, ways[n].diagnostic = 0, ++n;   /* (flag 2 and no count: it went in) */
  if ( !flag && !count && !(requested_count && requested_count <= 0x7fff) )
    ways[n].care = 0xffffffffu, ways[n].bits = word_after | 2, ways[n].diagnostic = 0, ++n;   /* (flag 2 and no count: both cleared) */
  return n;
}
