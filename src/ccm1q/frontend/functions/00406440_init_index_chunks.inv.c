/* Inverse of init_index_chunks (00406440), from its code: the index chunks DAT_004bd668 made
   anew (allocate_block1016): for the count, chunks of up to 112 entries (+4 halfword), each
   entry (+120 + 8i) {the minimum word, the flags word}, its byte (+6 + i) 0, linked by +0,
   the last's +0 0; the value the last chunk (for a count 0 the first, its words not set).
   So the chunk list before is lost (any); now it is such (inv_init_index_chunks_holds: 1
   when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned char *index_chunks_init __asm__("DAT_004bd668");
int inv_init_index_chunks_holds(unsigned int count, int flags_word, int minimum_word, const unsigned char *value)
{
  const unsigned char *chunk = index_chunks_init;
  if ( !count )
    return value == chunk;
  for ( ;; )
  {
    unsigned int here = count > 112 ? 112 : count, k;
    if ( !chunk || *(const unsigned short *)(chunk + 4) != here )
      return 0;
    for ( k = 0; k < here; ++k )
      if ( *(const int *)(chunk + 120 + 8 * k) != minimum_word || *(const int *)(chunk + 124 + 8 * k) != flags_word || chunk[6 + k] )
        return 0;
    count -= here;
    if ( !count )
      return !*(const unsigned int *)chunk && value == chunk;
    chunk = *(const unsigned char *const *)chunk;
  }
}
