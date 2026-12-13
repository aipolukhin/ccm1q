#include "compiler_abi.h"
extern int push_numbered_scope(void);
extern unsigned int __cdecl allocate_block_scope(unsigned int **);
extern int current_block_scope;
extern int scope_stack_top;
unsigned int *__cdecl enter_block_scope(int number_it);

unsigned int *__cdecl enter_block_scope(int number_it)
{
  unsigned int *scope_view;
  unsigned int *scope;
  int sibling;

  if ( number_it )
    push_numbered_scope();
  allocate_block_scope(&scope);
  scope_view = scope;
  *scope = current_block_scope;
  *((unsigned short *)scope_view + 12) = *(unsigned short *)scope_stack_top;
  if ( *(unsigned int *)(current_block_scope + 4) )
  {
    for ( sibling = *(unsigned int *)(current_block_scope + 4); *(unsigned int *)(sibling + 8); sibling = *(unsigned int *)(sibling + 8) )
      ;
    *(unsigned int *)(sibling + 8) = scope;
  }
  else
  {
    *(unsigned int *)(current_block_scope + 4) = scope;
  }
  current_block_scope = (int)scope;
  return scope;
}
