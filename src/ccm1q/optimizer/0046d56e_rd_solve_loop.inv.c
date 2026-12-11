/* Inverse of rd_solve_loop (0046d56e), from its code: the solver's filter (DAT_004b8c24)
   current_or_listed_8c20 with its block DAT_004b8c28 the second argument and its record
   DAT_004b8c20 the first, the record sets solved (rd_solve), each block of the flow chain
   (DAT_004bdba4, by +0x40) the filter takes its statements' sets carried forward
   (records_forward); opt_5b: the dump's value (0046dba0), else 0.  So the state after reads
   so (the three words before any): 1, or 0 (-1 past the solver's model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int (__cdecl *filter_rd_solve_loop)(int) __asm__("DAT_004b8c24");
extern unsigned int filter_block_rd_solve_loop __asm__("DAT_004b8c28");
extern unsigned int filter_record_rd_solve_loop __asm__("DAT_004b8c20");
extern unsigned int *flow_tail_rd_solve_loop __asm__("DAT_004bdba4");
extern char opt_5b_rd_solve_loop __asm__("DAT_004be69b");
extern int __cdecl current_or_listed_8c20_loop(int block) __asm__("FUN_0046d5fd");

int inv_rd_solve_loop(unsigned int record, unsigned int block, int value)
{
  const unsigned int *b;
  int solved;
  if ( filter_rd_solve_loop != current_or_listed_8c20_loop || filter_block_rd_solve_loop != block || filter_record_rd_solve_loop != record
       || (!opt_5b_rd_solve_loop && value) )
    return 0;
  if ( (solved = inv_rd_solve()) != 1 )
    return solved;
  for ( b = flow_tail_rd_solve_loop; b; b = (const unsigned int *)b[16] )
    if ( inv_current_or_listed_8c20_holds(b, 1) == 1 && !inv_records_forward(b) )
      return 0;
  return 1;
}
