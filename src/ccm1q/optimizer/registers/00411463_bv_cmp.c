/* 00411463 bv_cmp (BINARY_PREFIX: strings bv_cmp - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_cmp_svect[] __asm__("s_bv_cmp_-_svect_004a20e8");
extern char str_bv_cmp_count[] __asm__("s_bv_cmp_-_count_004a20f8");
extern char str_bv_cmp_dvect[] __asm__("s_bv_cmp_-_dvect_004a2108");
int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");

int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second)
{
  unsigned int i; // [esp+Ch] [ebp-Ch]

  while ( first )
  {
    if ( !second )
      ccm_template_error(str_bv_cmp_svect);
    if ( first->word_count != second->word_count )
      ccm_template_error(str_bv_cmp_count);
    for ( i = 0; first->word_count > i; ++i )
    {
      if ( *(&first->first_word + i) != *(&second->first_word + i) )
        return 1;
    }
    first = first->next;
    second = second->next;
  }
  if ( second )
    ccm_template_error(str_bv_cmp_dvect);
  return 0;
}
