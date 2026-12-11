/* 00410f74 bv_and_any (READ: bit vector AND, nonzero left) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_and_svect_004a1fa8[] __asm__("s_bv_and_-_svect_004a1fa8");
extern char str_bv_and_count_004a1fb8[] __asm__("s_bv_and_-_count_004a1fb8");
extern char str_bv_and_dvect_004a1fc8[] __asm__("s_bv_and_-_dvect_004a1fc8");
int __cdecl bv_and_any(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_00410f74");

int __cdecl bv_and_any(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source)
{
  unsigned int word_index; // [esp+Ch] [ebp-10h]
  int has_nonzero_word; // [esp+18h] [ebp-4h]

  has_nonzero_word = 0;
  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_and_svect_004a1fa8);
    if ( destination->word_count != source->word_count )
      ccm_template_error(str_bv_and_count_004a1fb8);
    for ( word_index = 0; destination->word_count > word_index; ++word_index )
    {
      *(&destination->first_word + word_index) &= *(&source->first_word + word_index);
      if ( *(&destination->first_word + word_index) )
        has_nonzero_word |= 1u;
    }
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_and_dvect_004a1fc8);
  return has_nonzero_word;
}
