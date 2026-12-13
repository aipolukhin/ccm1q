/* Clear the pending stack-pop byte count and emission range. */
#include "compiler_abi.h"

extern int pending_stack_pop_bytes;
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
void backend_begin_saved_codegen_context(void)
{
  pending_stack_pop_bytes = 0;
  stack_pop_region_begin = 0;
  stack_pop_region_end = 0;
}
