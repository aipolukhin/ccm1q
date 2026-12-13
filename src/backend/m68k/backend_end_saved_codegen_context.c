/* Keep the deferred stack-pop region, account for its bytes and clear the pending
 * state. */
#include "compiler_abi.h"
extern int __cdecl keep_drop_region(int before_position, int after_position);
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
extern int emitted_stack_pop_bytes;
extern int pending_stack_pop_bytes;
extern void __cdecl backend_begin_saved_codegen_context();
void backend_end_saved_codegen_context();

void backend_end_saved_codegen_context()
{
  if ( stack_pop_region_begin )
  {
    keep_drop_region(stack_pop_region_begin, stack_pop_region_end);
    emitted_stack_pop_bytes += pending_stack_pop_bytes;
    backend_begin_saved_codegen_context();
  }
}
