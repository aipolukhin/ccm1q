#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_bv_set[];
extern int bitmap_bit_masks[32];
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value)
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
  bit_mask = bitmap_bit_masks[bit_index & 0x1F];
  if ( nonzero_value )
  {
    result = bitmap_bit_masks[bit_index & 0x1F];
    *(&head->first_word + word_in_chunk) |= bit_mask;
  }
  else
  {
    *(&head->first_word + word_in_chunk) &= ~bit_mask;
    return ~bit_mask;
  }
  return result;
}
