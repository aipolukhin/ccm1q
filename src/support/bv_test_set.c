#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
extern unsigned int bit_masks[32];
extern char invalid_bitmap_index[];
int __cdecl bv_test_set(SdsBitmapChunk *bitmap, unsigned int bit_index);

int __cdecl bv_test_set(SdsBitmapChunk *bitmap, unsigned int bit_index)
{
  unsigned int word_index = bit_index >> 5;
  while (bitmap && bitmap->word_count <= word_index)
  {
    word_index -= bitmap->word_count;
    bitmap = bitmap->next;
  }
  if (!bitmap)
    ccm_template_error(invalid_bitmap_index);

  unsigned int *word = &bitmap->first_word + word_index;
  unsigned int mask = bit_masks[bit_index & 31];
  int was_set = (*word & mask) != 0;
  *word |= mask;
  return was_set;
}
