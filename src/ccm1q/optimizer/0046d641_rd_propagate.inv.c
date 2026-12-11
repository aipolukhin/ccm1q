/* Inverse of rd_propagate (0046d641), from its code: the solver's filter (DAT_004b8c24)
   none, the record sets solved (rd_solve), each block from the first (by word 0) its
   statements' sets carried forward (records_forward); opt_5b: the dump's value (0046dba0),
   else 0.  So the state after reads so (the filter's word before any): inv_rd_solve and
   inv_records_forward of every block, the filter 0, the value 0 without opt_5b: 1, or 0
   (-1 past the solver's model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int (__cdecl *filter_rd_propagate)(int) __asm__("DAT_004b8c24");
extern char opt_5b_rd_propagate __asm__("DAT_004be69b");

int inv_rd_propagate(const unsigned int *first_block, unsigned int value)
{
  const unsigned int *block;
  int solved;
  if ( filter_rd_propagate || (!opt_5b_rd_propagate && value) )
    return 0;
  if ( (solved = inv_rd_solve()) != 1 )
    return solved;
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
    if ( !inv_records_forward(block) )
      return 0;
  return 1;
}
