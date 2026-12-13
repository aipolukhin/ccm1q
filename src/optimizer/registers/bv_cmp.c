#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_cmp_svect[];
extern char str_bv_cmp_count[];
extern char str_bv_cmp_dvect[];
int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);

int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second)
{
  unsigned int i;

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
