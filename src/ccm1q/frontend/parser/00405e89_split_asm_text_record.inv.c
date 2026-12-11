/* Inverse of split_asm_text_record (00405e89), from its code: the record ended (a zero at
   its signed length +4), a new record (the pool's) of its kind (+5) with +6 2 and the
   word given at +8 chained after it (word 0), then a new empty record (+6 1, no next,
   length 0) of the kind chained after that; the value the empty one.  So the word is the
   middle record's +8 (inv_split_asm_text_record: 1 and it in *word when the chain is so, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_split_asm_text_record(const unsigned char *record, const unsigned char *value, unsigned int *word)
{
  const unsigned char *middle = *(const unsigned char *const *)record;
  if ( record[8 + (signed char)record[4]] || !middle || middle[5] != record[5] || middle[6] != 2 || *(const unsigned char *const *)middle != value
       || value[5] != record[5] || value[6] != 1 || *(const unsigned int *)value || value[4] )
    return 0;
  *word = *(const unsigned int *)(middle + 8);
  return 1;
}
