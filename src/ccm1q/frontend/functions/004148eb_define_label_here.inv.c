/* Inverse of define_label_here (004148eb), from its code: along the label's pending jumps
   (+0x0c cells: next +0, jump block +4) each jump targeted at the current block
   (DAT_004bd66c; set_jump_target) unless the flags have 0x200 (under opt_50_dialect the
   C++ step 0042b46e: not followed, -1); then the label's +0x0c the current block and its
   +8 byte 1, the value the label.  So the cells before (their words, the list +0x0c
   overwritten) and the trace of the set_jump_target calls are a member when the code run
   on them gives the trace and the label now (inv_define_label_here_member: 1, or 0; -1
   unmodelled).  The calls' effects are set_jump_target's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_label_here __asm__("DAT_004bd66c");
extern char opt_50_dialect_label_here __asm__("DAT_004be690");
int inv_define_label_here_member(const unsigned int *label, unsigned int flags, const unsigned int *value, const unsigned int *jumps_before, int jump_count,
                                 const InvDriverCall *calls, int count)
{
  int k, at = 0;
  if ( opt_50_dialect_label_here )
    return -1;
  for ( k = 0; k < jump_count; ++k )
    if ( !(flags & 0x200) )
    {
      if ( at >= count || calls[at].kind != INV_DRIVER_JUMP_TARGET || calls[at].a != jumps_before[k] || calls[at].b != (unsigned int)current_block_label_here )
        return 0;
      ++at;
    }
  return at == count && value == label && (const unsigned int *)label[3] == current_block_label_here && ((const unsigned char *)label)[8] == 1;
}
