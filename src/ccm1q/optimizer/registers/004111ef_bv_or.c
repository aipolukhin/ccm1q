/* 004111ef bv_or (BINARY_PREFIX: strings bv_or - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_or_svect[] __asm__("s_bv_or_-_svect_004a2040");
extern char str_bv_or_count[] __asm__("s_bv_or_-_count_004a2050");
extern char str_bv_or_dvect[] __asm__("s_bv_or_-_dvect_004a2060");
void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");

void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source)
{
  unsigned int i; // [esp+10h] [ebp-14h]
  unsigned int word_count; // [esp+18h] [ebp-Ch]

  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_or_svect);
    word_count = destination->word_count;
    if ( source->word_count != word_count )
      ccm_template_error(str_bv_or_count);
    for ( i = 0; word_count > i; ++i )
      *(&destination->first_word + i) |= *(&source->first_word + i);
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_or_dvect);
}
