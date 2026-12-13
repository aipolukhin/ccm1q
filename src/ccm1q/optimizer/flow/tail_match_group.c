#include "compiler_abi.h"
extern int tail_match_groups;
extern unsigned int *__cdecl allocate_tail_merge_group(unsigned int *);
unsigned int *__cdecl tail_match_group(int block);

unsigned int *__cdecl tail_match_group(int block)
{
  unsigned int *before;
  unsigned int *scan;
  unsigned int *group;
  unsigned int *last;

  for ( group = (unsigned int *)tail_match_groups; group; group = (unsigned int *)*last )
  {
    last = group;
    if ( group[1] == block )
      break;
  }
  if ( !group )
  {
    allocate_tail_merge_group(&group);
    last = group;
    group[1] = block;
    last[2] = 0;
    before = 0;
    for ( scan = (unsigned int *)tail_match_groups; scan && *(unsigned int *)(scan[1] + 56) > *(unsigned int *)(block + 56); scan = (unsigned int *)*scan )
      before = scan;
    if ( before )
    {
      *group = scan;
      *before = group;
    }
    else
    {
      *group = tail_match_groups;
      tail_match_groups = (int)group;
    }
  }
  return group;
}
