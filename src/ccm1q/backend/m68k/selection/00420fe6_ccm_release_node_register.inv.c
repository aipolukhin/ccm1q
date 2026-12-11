/* Inverse of ccm_release_node_register (00420fe6), from its code: ccm_release_register
   of the node's register (+0x1c).  So by inv_ccm_release_register: the registers of that
   kept mask (the node's), the busy bits freed. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_release_node_register(unsigned int kept_mask, unsigned int *free_bits, InvValueSet *registers)
{
  return inv_ccm_release_register(kept_mask, free_bits, registers);
}
