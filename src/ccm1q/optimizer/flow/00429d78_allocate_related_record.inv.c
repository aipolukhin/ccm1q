/* Inverse of allocate_related_record (00429d78), from its code: a 24-byte record
   (bufd_ptrs of DAT_004a2b54) with its index (+4) -1 and status (+0x14 byte) 1.  So a record
   after has those: 1 (the rest as the pool left it). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_related_record(const unsigned int *record)
{
  return record[1] == 0xffffffffu && ((const signed char *)record)[0x14] == 1;
}
