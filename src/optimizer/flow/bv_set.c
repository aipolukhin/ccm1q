#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_set[];
extern int ccm1q_ref_bit_masks_storage[32];
unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);

unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value)
{
  unsigned int result;
  int bit_mask;
  unsigned int word_in_chunk;

  word_in_chunk = bit_index >> 5;
  while ( head && head->word_count <= word_in_chunk )
  {
    word_in_chunk -= head->word_count;
    head = head->next;
  }
  if ( !head )
    ccm_template_error(str_bv_set);
  bit_mask = ccm1q_ref_bit_masks_storage[bit_index & 0x1F];
  if ( nonzero_value )
  {
    result = ccm1q_ref_bit_masks_storage[bit_index & 0x1F];
    *(&head->first_word + word_in_chunk) |= bit_mask;
  }
  else
  {
    *(&head->first_word + word_in_chunk) &= ~bit_mask;
    return ~bit_mask;
  }
  return result;
}
