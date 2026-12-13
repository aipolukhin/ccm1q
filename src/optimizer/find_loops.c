#include "compiler_abi.h"
extern int ccm1q_ref_loop_roots;
extern unsigned int __cdecl find_back_edges(unsigned int *);
unsigned int *__cdecl find_loops(unsigned int *first_block);

unsigned int *__cdecl find_loops(unsigned int *first_block)
{
  unsigned int *result;
  unsigned int *tree_root;
  unsigned int *block;

  ccm1q_ref_loop_roots = 0;
  for ( tree_root = first_block; tree_root; tree_root = (unsigned int *)tree_root[21] )
    find_back_edges(tree_root);
  result = first_block;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    if ( block[34] )
      block[35] = *(unsigned int *)(block[34] + 20);
    result = (unsigned int *)*block;
  }
  return result;
}
