/* 0041105a bv_sub (BINARY_PREFIX: strings bv_sub - count/dvect/svect) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_sub_svect_004a1fd8[] __asm__("s_bv_sub_-_svect_004a1fd8");
extern char str_bv_sub_count_004a1fe8[] __asm__("s_bv_sub_-_count_004a1fe8");
extern char str_bv_sub_dvect[] __asm__("s_bv_sub_-_dvect_004a1ff8");
void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");

void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source)
{
  unsigned int i; // [esp+Ch] [ebp-Ch]

  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_sub_svect_004a1fd8);
    if ( destination->word_count != source->word_count )
      ccm_template_error(str_bv_sub_count_004a1fe8);
    for ( i = 0; destination->word_count > i; ++i )
      *(&destination->first_word + i) &= ~*(&source->first_word + i);
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_sub_dvect);
}
