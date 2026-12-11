/* 004112bf bv_is_and_null (BINARY_PREFIX: strings bv_is_and_null - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_is_and_null_svect[] __asm__("s_bv_is_and_null_-_svect_004a2070");
extern char str_bv_is_and_null_count[] __asm__("s_bv_is_and_null_-_count_004a2088");
extern char str_bv_is_and_null_dvect[] __asm__("s_bv_is_and_null_-_dvect_004a20a0");
int __cdecl bv_is_and_null(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_004112bf");

int __cdecl bv_is_and_null(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second)
{
  unsigned int i; // [esp+10h] [ebp-14h]
  unsigned int word_count; // [esp+18h] [ebp-Ch]

  while ( first )
  {
    if ( !second )
      ccm_template_error(str_bv_is_and_null_svect);
    word_count = first->word_count;
    if ( second->word_count != word_count )
      ccm_template_error(str_bv_is_and_null_count);
    for ( i = 0; word_count > i; ++i )
    {
      if ( (*(&second->first_word + i) & *(&first->first_word + i)) != 0 )
        return 0;
    }
    first = first->next;
    second = second->next;
  }
  if ( second )
    ccm_template_error(str_bv_is_and_null_dvect);
  return 1;
}
