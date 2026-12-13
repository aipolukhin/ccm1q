#include "compiler_abi.h"
extern unsigned int *__cdecl take_and_add_member(int, int, char, unsigned int *);
extern void __cdecl decrement_tree_counts(unsigned int *);
extern int last_natural_loop;
extern int ccm1q_ref_loop_roots;
int __cdecl dissolve_loop(int parent_record, int loop_record);

int __cdecl dissolve_loop(int parent_record, int loop_record)
{
  int result;
  int member_index;
  int member_count;
  unsigned int *member_chunk;
  int predecessor_loop;
  unsigned int *last_child;
  int sibling_walk;

  take_and_add_member(parent_record, *(unsigned int *)(loop_record + 12), *(unsigned char *)(loop_record + 24), (unsigned int *)loop_record);
  for ( member_chunk = *(unsigned int **)(loop_record + 16); member_chunk; member_chunk = (unsigned int *)*member_chunk )
  {
    member_count = member_chunk[1];
    for ( member_index = 0; member_count > member_index; ++member_index )
      take_and_add_member(parent_record, member_chunk[member_index + 2], *((unsigned char *)member_chunk + member_index + 104), (unsigned int *)loop_record);
  }
  decrement_tree_counts(*(unsigned int **)(loop_record + 8));
  for ( last_child = *(unsigned int **)(loop_record + 8); last_child && last_child[1]; last_child = (unsigned int *)last_child[1] )
    ;
  if ( last_child )
  {
    last_child[1] = *(unsigned int *)(loop_record + 4);
    *last_child = *(unsigned int *)loop_record;
    *(unsigned int *)(loop_record + 4) = *(unsigned int *)(loop_record + 8);
    if ( last_natural_loop == loop_record )
      last_natural_loop = (int)last_child;
  }
  predecessor_loop = 0;
  if ( *(unsigned int *)(loop_record + 20) == 1 )
    sibling_walk = ccm1q_ref_loop_roots;
  else
    sibling_walk = *(unsigned int *)(*(unsigned int *)loop_record + 8);
  while ( sibling_walk != loop_record )
  {
    predecessor_loop = sibling_walk;
    sibling_walk = *(unsigned int *)(sibling_walk + 4);
  }
  if ( predecessor_loop )
  {
    *(unsigned int *)(predecessor_loop + 4) = *(unsigned int *)(loop_record + 4);
  }
  else if ( *(unsigned int *)(loop_record + 20) == 1 )
  {
    ccm1q_ref_loop_roots = *(unsigned int *)(loop_record + 4);
  }
  else
  {
    *(unsigned int *)(*(unsigned int *)loop_record + 8) = *(unsigned int *)(loop_record + 4);
  }
  result = loop_record;
  if ( last_natural_loop == loop_record )
  {
    last_natural_loop = predecessor_loop;
    return predecessor_loop;
  }
  return result;
}
