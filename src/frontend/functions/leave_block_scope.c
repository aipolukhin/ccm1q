#include "compiler_abi.h"
extern int current_block_scope;
extern int advance_counter(void);
int __cdecl leave_block_scope(int advance);

int __cdecl leave_block_scope(int advance)
{
  int result;

  result = current_block_scope;
  if ( *(unsigned int *)current_block_scope )
  {
    result = *(unsigned int *)current_block_scope;
    current_block_scope = *(unsigned int *)current_block_scope;
  }
  if ( advance )
    return advance_counter();
  return result;
}
