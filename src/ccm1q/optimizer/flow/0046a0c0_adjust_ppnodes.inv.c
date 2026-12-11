/* Inverse of adjust_ppnodes (0046a0c0), from its code: (opt_5b notes) along the chain
   DAT_004b8be0 (by +0x18), a record of the old context (+0x0c) gets the new one, its use
   (+0x10) the new context's of its identity (+8; find_rewrite_use without making one), its
   node (+0x14) the single occurrence of it in the new context's tree (find_single_occurrence
   of item_tree).  So a record now of the new context was of the old or the new before; its
   use reads so; its node before any (lost: a node the same as the one now when not 0).
   inv_adjust_ppnodes_holds checks the records now: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *chain_ppnodes __asm__("DAT_004b8be0");

int inv_adjust_ppnodes_holds(const unsigned char *context)
{
  const unsigned int *record;
  for ( record = chain_ppnodes; record; record = (const unsigned int *)record[6] )
    if ( (const unsigned char *)record[3] == context )
    {
      const unsigned int *use;
      for ( use = *(const unsigned int *const *)(context + 0x1c); use && (use[3] || use[4] != record[2]); use = (const unsigned int *)use[0] )
        ;
      if ( (const unsigned int *)record[4] != use )
        return 0;
    }
  return 1;
}
