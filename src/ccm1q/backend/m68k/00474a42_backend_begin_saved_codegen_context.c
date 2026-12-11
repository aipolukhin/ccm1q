/* 00474a42. Clear the pending stack-pop byte count and emission range. */
#include "ccm1q_raw.h"
extern int pending_stack_pop_bytes __asm__("DAT_004bcce0");
extern int stack_pop_region_begin __asm__("DAT_004bcce4");
extern int stack_pop_region_end __asm__("DAT_004bcce8");
void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");

void __cdecl backend_begin_saved_codegen_context()
{
  pending_stack_pop_bytes = 0;
  stack_pop_region_begin = 0;
  stack_pop_region_end = 0;
}
