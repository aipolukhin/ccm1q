/* Inverse of cost_threshold (004046e1), from its code: weighted_cost without scales (1, 1)
   of the pair cost_threshold_table[2 kind + marker].  So a value gives the table's pairs
   (of its 40, to the next datum) whose weighted cost it is: their indices i (*indices,
   their number); a kind and marker 2 kind + marker = i (the callers' marker 0 or 1: kind
   i / 2, marker i % 2). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int cost_threshold_table_inverse[80] __asm__("DAT_004a4a28");

int inv_cost_threshold(int value, int *indices, int max)
{
  int i, n = 0;
  for ( i = 0; i < 40; ++i )   /* (a table lookup's preimage: its entries) */
    if ( inv_weighted_cost_holds(0, cost_threshold_table_inverse + 2 * i, value) == 1 && n < max )
      indices[n++] = i;
  return n;
}
