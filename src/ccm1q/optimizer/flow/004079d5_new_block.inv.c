/* Inverse of new_block (004079d5), from its code: the globals last_action_kind and
   last_listing_line_number cleared (clear_globals_70b8), a flow block (allocate_flow_block)
   with +8, +0x0c, +4, word 0, +0x28, +0x18, +0x1c 0, its end kind (+0x24) 1, its action list
   begun (init_block_tail; under options byte 0x56 its restore_action_context sets
   last_action_kind from the tail word the fresh block held before, lost: any).  So a block
   after has those: 1 (its action the tail's). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_56_new_block __asm__("DAT_004be696");
extern unsigned int last_listing_line_number_new_block __asm__("DAT_004b70bc");

int inv_new_block(const unsigned int *block)
{
  const unsigned int *action;
  return !block[0] && !block[1] && !block[2] && !block[3] && !block[6] && !block[7] && ((const unsigned char *)block)[36] == 1 && !block[10]
         && (opt_56_new_block ? !last_listing_line_number_new_block : inv_clear_globals_70b8())
         && block[15] == 0xffffffffu && block[18] == 0xffffffffu && block[22] == 1 && inv_init_block_tail(block, &action) == 1;
}
