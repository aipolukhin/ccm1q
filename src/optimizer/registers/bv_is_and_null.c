#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_is_and_null_svect[];
extern char str_bv_is_and_null_count[];
extern char str_bv_is_and_null_dvect[];
int __cdecl bv_is_and_null(const SdsBitmapChunk *first, const SdsBitmapChunk *second);

int __cdecl bv_is_and_null(const SdsBitmapChunk *first, const SdsBitmapChunk *second)
{
  unsigned int i;
  unsigned int word_count;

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
