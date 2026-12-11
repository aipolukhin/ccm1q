/* Inverse of find_loop_invariants (00455890), from its code: the first block kept
   (DAT_004b8690); without inline asm (DAT_004be87c) and with opt_70 the loops' invariants
   (invariants_over_loops of the roots DAT_004bd610; opt_5b the dumps); the value the asm
   flag, else opt_70, else opt_5b (or the dump's).  So the state after reads the first
   block, the calls made that one (calls[]: its argument; its effects its inverse's), the
   value so: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *first_block_invariants __asm__("DAT_004b8690");
extern char has_inline_asm_invariants __asm__("DAT_004be87c");
extern char opt_70_invariants __asm__("DAT_004be6b0");
extern char opt_5b_invariants __asm__("DAT_004be69b");
extern unsigned int *loop_roots_invariants __asm__("DAT_004bd610");

int inv_find_loop_invariants(const unsigned int *first, int value, const unsigned int *const *calls, int count)
{
  if ( first_block_invariants != first )
    return 0;
  if ( has_inline_asm_invariants )
    return !count && value == has_inline_asm_invariants;
  if ( !opt_70_invariants )
    return !count && !value;
  return count == 1 && calls[0] == loop_roots_invariants && (opt_5b_invariants || value == opt_5b_invariants);
}
