/* Inverse of free_rewrite_use (00461c73), from its code: a use without +0x0c, with an
   owner (+0x10) and record chunks (+0x1c: by word 0, a count +4, the events from +8) frees
   each event's definition (free_objdef: the owner's first unfreed one of it); the use
   pushed on the free list (DAT_004b8794: its word 0 the head before).  So the use gives
   the head before (its word 0); the definitions' marks before by membership
   (inv_free_rewrite_use_member: a state before, the frees made again on it, the marks
   now).  1 when the use heads the list. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free_list_free __asm__("DAT_004b8794");

int inv_free_rewrite_use(const unsigned int *use, const unsigned int **head_before)
{
  *head_before = (const unsigned int *)use[0];
  return rewrite_use_free_list_free == use;
}

int inv_free_rewrite_use_member(const unsigned int *use, const unsigned char *marks_before, int count)
{
  static unsigned char marks[4096];
  const unsigned int *definition, *chunk;
  int k, j;
  if ( use[3] || !use[4] || !use[7] )
    return 1;
  if ( count > 4096 )
    return -1;
  memcpy(marks, marks_before, (unsigned int)count);
  for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
    {
      for ( k = 0, definition = (const unsigned int *)((const unsigned int *)use[4])[20]; definition && k < count; definition = (const unsigned int *)definition[0], ++k )
        if ( !marks[k] && definition[1] == chunk[2 + j] )
          break;
      if ( !definition || k == count )
        return 0;
      marks[k] = 1;
    }
  for ( k = 0, definition = (const unsigned int *)((const unsigned int *)use[4])[20]; definition && k < count; definition = (const unsigned int *)definition[0], ++k )
    if ( marks[k] != ((const unsigned char *)definition)[20] )
      return 0;
  return 1;
}
