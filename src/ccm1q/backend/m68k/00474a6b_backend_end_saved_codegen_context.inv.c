/* Inverse of backend_end_saved_codegen_context (00474a6b), from its code: with a stack pop
   region begun, keep_drop_region of its two positions, the pending pop bytes added to the
   emitted ones, the region and pending bytes reset to 0 (backend_begin_saved_codegen_
   context); without one nothing.  So a region begun after it is impossible (0); else the
   ways: bit 0, nothing ran (the state as it is); bit 1, a region ran — its end and pending
   bytes 0 now, its positions a pair of kept marker places in the stream
   (inv_keep_drop_region_places: every pair a preimage), the emitted bytes before plus
   the pending ones the emitted bytes now (any split). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int stack_pop_region_begin_inverse __asm__("DAT_004bcce4");
extern int stack_pop_region_end_inverse __asm__("DAT_004bcce8");
extern int pending_stack_pop_bytes_inverse __asm__("DAT_004bcce0");

int inv_backend_end_saved_codegen_context(const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max)
{
  int ways = 1;
  if ( stack_pop_region_begin_inverse )
    return 0;
  if ( !stack_pop_region_end_inverse && !pending_stack_pop_bytes_inverse
       && inv_keep_drop_region_places(stream, length, befores, before_count, afters, after_count, max) )
    ways |= 2;
  return ways;
}
