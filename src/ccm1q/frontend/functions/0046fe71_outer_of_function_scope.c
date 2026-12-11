/* 0046fe71 outer_of_function_scope (READ: the function block scope DAT_004be880 mapped to its +4 word, any other as it is (find_scopes)) */
#include "ccm1q_raw.h"
extern int function_block_scope __asm__("DAT_004be880");
int __cdecl outer_of_function_scope(int scope) __asm__("FUN_0046fe71");

int __cdecl outer_of_function_scope(int scope)
{
  if ( function_block_scope == scope )
    return *(_DWORD *)(function_block_scope + 4);
  else
    return scope;
}
