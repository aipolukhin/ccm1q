/* Inverse of lv_propagate (0045750a), from its code: the solver's filter (DAT_004b8748)
   none, the variable sets solved (lv_solve), each block from the first (by word 0) its
   statements' sets carried backward (live_out_backward); opt_5b: the dump's value
   (00457b42), else 0.  So the state after reads so (the filter's word before any):
   inv_lv_solve and inv_live_out_backward of every block, the filter 0, the value 0
   without opt_5b: 1, or 0 (-1 past the solver's model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int (__cdecl *filter_lv_propagate)(int) __asm__("DAT_004b8748");
extern char opt_5b_lv_propagate __asm__("DAT_004be69b");

int inv_lv_propagate(const unsigned int *first_block, int value)
{
  const unsigned int *block;
  int solved;
  if ( filter_lv_propagate || (!opt_5b_lv_propagate && value) )
    return 0;
  if ( (solved = inv_lv_solve()) != 1 )
    return solved;
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
    if ( !inv_live_out_backward(block) )
      return 0;
  return 1;
}
