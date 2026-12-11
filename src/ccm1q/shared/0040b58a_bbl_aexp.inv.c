/* Inverse of bbl_aexp (0040b58a), from its code: the tree's 0x80 flags cleared
   (clear_tree_flag_80), (opt_5b: a dump, refused -1); a block of exit kind 1 (+0x24) made the
   current one for bb_aen_blk of it and the tree (effects not split), the value the current
   block after it and the current block restored; another kind an internal error (-1).  So the
   trace (bb_aen_blk's record with the current block after) and the states give the block and
   the tree (inv_bbl_aexp_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5b_bbl_aexp __asm__("DAT_004be69b");

int inv_bbl_aexp_member(const unsigned char *block, int exit_kind, const void *tree, unsigned int value, unsigned int current_before, unsigned int current_after,
                        const InvDriverCall *calls, int count)
{
  if ( opt_5b_bbl_aexp || exit_kind != 1 )
    return -1;   /* (the dump; bbl_aexp: ccm_template_error) */
  return count == 1 && calls[0].kind == INV_DRIVER_BB_AEN_BLK && calls[0].a == (unsigned int)block && calls[0].b == (unsigned int)tree && calls[0].c == 0
         && calls[0].out == value && current_after == current_before;
}
