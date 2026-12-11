/* Inverse of bbl_ebcc (0040b42d), from its code: the condition's 0x80 flags cleared
   (clear_tree_flag_80), (opt_5b: a dump, refused -1); a block of exit kind 1 (+0x24) made the
   current one for bb_ebcc of the condition, the current block after it given back (*block_after)
   and the current block restored, the value bb_ebcc's; another kind an internal error (-1).
   So the trace (bb_ebcc's record with the current block after), the exit kind before and the
   states give the condition (inv_bbl_ebcc_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5b_bbl_ebcc __asm__("DAT_004be69b");

int inv_bbl_ebcc_member(const unsigned char *block, int exit_kind, const void *condition, unsigned int block_after, unsigned int value, unsigned int current_before,
                        unsigned int current_after, const InvDriverCall *calls, int count)
{
  if ( opt_5b_bbl_ebcc || exit_kind != 1 )
    return -1;   /* (the dump; bbl_ebcc: ccm_template_error) */
  return count == 1 && calls[0].kind == INV_DRIVER_BB_EBCC && calls[0].a == (unsigned int)condition && calls[0].value == value && calls[0].out == block_after
         && current_after == current_before;
}
