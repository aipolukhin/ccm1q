#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_test[];
extern int ccm1q_ref_bit_masks_storage[32];
int __cdecl bv_test(unsigned int *vector, unsigned int bit);

 


int __cdecl bv_test_with_word_index(unsigned int *vector, unsigned int bit, int *chunk_word_index)
{
  int word_index;
  unsigned int *chunk;

  word_index = bit >> 5;
  while ( vector )
  {
    chunk = vector;
    word_index -= vector[1];
    if ( word_index < 0 )
      break;
    vector = (unsigned int *)*vector;
  }
  if ( !vector )
    ccm_template_error(str_bv_test);
  word_index += chunk[1];
  if ( chunk_word_index )
    *chunk_word_index = word_index;
  return (chunk[word_index + 2] & ccm1q_ref_bit_masks_storage[bit & 0x1F]) != 0;
}

int __cdecl bv_test(unsigned int *vector, unsigned int bit)
{
  return bv_test_with_word_index(vector, bit, 0);
}
