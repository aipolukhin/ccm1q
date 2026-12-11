/* Inverse of new_asm_text_record (00405dac), from its code: a record from the pool
   (alloc_pool_2b38_68) with +0 none, +4 0, +5 the kind given, +6 1; the value it.  So the
   kind is its +5 byte (inv_new_asm_text_record: 1 and the kind in *kind when the record
   is so, 0 not; the allocation is the pool's). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_new_asm_text_record(const unsigned char *record, signed char *kind)
{
  if ( !record || *(const unsigned int *)record || record[4] || record[6] != 1 )
    return 0;
  *kind = (signed char)record[5];
  return 1;
}
