#include "compiler_abi.h"
unsigned int *__cdecl insert_tail_match(int group, unsigned int *match);

unsigned int *__cdecl insert_tail_match(int group, unsigned int *match)
{
  unsigned int *scan;
  unsigned int match_count;
  unsigned int *before;

  match_count = match[1];
  before = 0;
  for ( scan = *(unsigned int **)(group + 8); scan && scan[1] <= match_count && (scan[1] != match_count || scan[4] <= match[4]); scan = (unsigned int *)*scan )
    before = scan;
  *match = scan;
  if ( before )
    *before = match;
  else
    *(unsigned int *)(group + 8) = match;
  return match;
}
