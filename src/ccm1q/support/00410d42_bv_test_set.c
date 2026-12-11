/* 00410d42 BINARY: return the old value of a bit and set it in the same word. */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern unsigned int bit_masks[32] __asm__("DAT_004a1ed0");
extern char invalid_bitmap_index[] __asm__("s_bv_test_set_004a1f64");
BOOL __cdecl bv_test_set(SdsBitmapChunkCandidate *bitmap, unsigned int bit_index) __asm__("FUN_00410d42");

BOOL __cdecl bv_test_set(SdsBitmapChunkCandidate *bitmap, unsigned int bit_index)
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
  BOOL was_set = (*word & mask) != 0;
  *word |= mask;
  return was_set;
}
