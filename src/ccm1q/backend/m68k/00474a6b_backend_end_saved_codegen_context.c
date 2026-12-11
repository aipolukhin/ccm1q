/* 00474a6b. Keep the deferred stack-pop region, account for its bytes and clear the pending
 * state. */
#include "ccm1q_raw.h"
extern int __cdecl keep_drop_region(int before_position, int after_position) __asm__("FUN_00466712");
extern int stack_pop_region_begin __asm__("DAT_004bcce4");
extern int stack_pop_region_end __asm__("DAT_004bcce8");
extern int emitted_stack_pop_bytes __asm__("DAT_004bccd4");
extern int pending_stack_pop_bytes __asm__("DAT_004bcce0");
extern void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");
void backend_end_saved_codegen_context() __asm__("FUN_00474a6b");

void backend_end_saved_codegen_context()
{
  if ( stack_pop_region_begin )
  {
    keep_drop_region(stack_pop_region_begin, stack_pop_region_end);
    emitted_stack_pop_bytes += pending_stack_pop_bytes;
    backend_begin_saved_codegen_context();
  }
}
