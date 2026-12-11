/* 0040ab24 begin_function_scope (READ: a new 28-byte scope (allocate_block28_30) as the function block scope DAT_004be880 and the current block scope DAT_004be878, its +0x18 halfword the scope stack top's first) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl allocate_block28_30(int *) __asm__("FUN_00429b07");
extern int function_block_scope __asm__("DAT_004be880");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int current_block_scope __asm__("DAT_004be878");
int begin_function_scope() __asm__("FUN_0040ab24");

int begin_function_scope()
{
  allocate_block28_30(&function_block_scope);
  *(_WORD *)(function_block_scope + 24) = *(_WORD *)scope_stack_top;
  current_block_scope = function_block_scope;
  return function_block_scope;
}
