/* Inverse of flush_unit_block (004478b0), from its code: outside a function (the current
   block the unit block) the unit's pending blocks generated (genblk) and the generation
   begun again from the unit block (init_generation), the value 1; inside one nothing, the
   value 0.  So the trace of those calls and the value are a member when the code run on
   the current and the unit block gives them (inv_flush_unit_block_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_flush_unit_block_member(const void *current_block, const void *unit_block, int value, const InvDriverCall *calls, int count)
{
  if ( current_block != unit_block )
    return !count && !value;
  return count == 2 && calls[0].kind == INV_DRIVER_GENBLK && calls[0].a == (unsigned int)unit_block && calls[1].kind == INV_DRIVER_INIT_GENERATION
         && calls[1].a == (unsigned int)unit_block && value == 1;
}
