/* 00410dff bv_set (READ: a bit vector bit set or cleared (string bv_set)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_set[] __asm__("s_bv_set_004a1f70");
extern int ccm1q_ref_004a1ed0[32] __asm__("DAT_004a1ed0");
unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");

unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value)
{
  unsigned int result; // eax
  int bit_mask; // [esp+10h] [ebp-Ch]
  unsigned int word_in_chunk; // [esp+14h] [ebp-8h]

  word_in_chunk = bit_index >> 5;
  while ( head && head->word_count <= word_in_chunk )
  {
    word_in_chunk -= head->word_count;
    head = head->next;
  }
  if ( !head )
    ccm_template_error(str_bv_set);
  bit_mask = ccm1q_ref_004a1ed0[bit_index & 0x1F];
  if ( nonzero_value )
  {
    result = ccm1q_ref_004a1ed0[bit_index & 0x1F];
    *(&head->first_word + word_in_chunk) |= bit_mask;
  }
  else
  {
    *(&head->first_word + word_in_chunk) &= ~bit_mask;
    return ~bit_mask;
  }
  return result;
}
