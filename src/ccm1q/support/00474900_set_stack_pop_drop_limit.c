/* 00474900 set_stack_pop_drop_limit (READ: stack_pop_drop_limit (emit_stack_pop's argument cleanup bound, 0x3f at start) set to the value, which it returns (#pragma stack_cleanup). Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern int stack_pop_drop_limit __asm__("DAT_004addcc");
int __cdecl set_stack_pop_drop_limit(int limit) __asm__("FUN_00474900");

int __cdecl set_stack_pop_drop_limit(int limit)
{
  stack_pop_drop_limit = limit;
  return limit;
}
