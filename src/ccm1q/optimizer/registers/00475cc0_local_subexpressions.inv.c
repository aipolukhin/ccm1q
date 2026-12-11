/* Inverse of local_subexpressions (00475cc0), from its code: under opt_72 every block (linked
   at +0) has its subexpression objects and candidates cleared, a 36/58 block allocated
   (allocate_block36_58 into its mark), its subexpressions scanned
   (scan_block_subexpressions), its costly objects promoted (promote_costly_objects), its
   common subexpressions replaced (replace_common_subexpression, the count summed) and the
   allocation freed back to the mark (vfree of the space); a replacement under opt_5b dumps
   the blocks (dump_blocks: a trap stub, -1); the value the opt_5b byte (or opt_72's when it
   is off).  So the blocks and the trace (the five records per block, the mark from the
   allocation's record) give the value; the lists before each block are overwritten: any
   (inv_local_subexpressions_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_72_local __asm__("DAT_004be6b2");
extern char opt_5b_function_dump_local __asm__("DAT_004be69b");
extern unsigned int allocation_space_local __asm__("DAT_004a2b58");
int inv_local_subexpressions_member(const unsigned int *blocks, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *block;
  int k = 0, replaced = 0;
  if ( !opt_72_local )
    return count == 0 && value == (int)opt_72_local;
  for ( block = blocks; block; block = (const unsigned int *)block[0], k += 5 )
  {
    if ( k + 4 >= count || calls[k].kind != INV_DRIVER_ALLOCATE36 || calls[k + 1].kind != INV_DRIVER_SCAN_BLOCK || calls[k + 1].a != (unsigned int)block
         || calls[k + 2].kind != INV_DRIVER_PROMOTE || calls[k + 3].kind != INV_DRIVER_CSE_REPLACE || calls[k + 4].kind != INV_DRIVER_VFREE
         || calls[k + 4].a != allocation_space_local || calls[k + 4].b != calls[k].out )
      return 0;
    replaced += (int)calls[k + 3].value;
  }
  if ( opt_5b_function_dump_local && replaced )
    return -1;
  return k == count && value == (int)opt_5b_function_dump_local;
}
