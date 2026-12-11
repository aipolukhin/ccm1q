/* 004113a6 bv_cpy (BINARY_PREFIX: strings bv_cpy - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_cpy_svect[] __asm__("s_bv_cpy_-_svect_004a20b8");
extern char str_bv_cpy_count[] __asm__("s_bv_cpy_-_count_004a20c8");
extern char str_bv_cpy_dvect[] __asm__("s_bv_cpy_-_dvect_004a20d8");
void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");

void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source)
{
  unsigned int i; // [esp+Ch] [ebp-Ch]

  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_cpy_svect);
    if ( source->word_count != destination->word_count )
      ccm_template_error(str_bv_cpy_count);
    for ( i = 0; destination->word_count > i; ++i )
      *(&destination->first_word + i) = *(&source->first_word + i);
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_cpy_dvect);
}
