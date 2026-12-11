/* Inverse of ccm_insert_identity_owner (0043d0eb), from its code: the owner pushed on its
   identity's bucket (DAT_004b81d0, the identity modulo 251): its +8 the bucket's head
   before.  So the owner gives the head before (its +8) and the identities: the residues
   whose bucket it heads (inv_ccm_identity_bucket: *residues, their number). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_insert_identity_owner(const unsigned int *owner, const void **head_before, unsigned int *residues, int max)
{
  *head_before = (const void *)owner[2];
  return inv_ccm_identity_bucket((int)owner, residues, max);
}
