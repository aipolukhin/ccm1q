#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_cpy_svect[];
extern char str_bv_cpy_count[];
extern char str_bv_cpy_dvect[];
void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);

void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int i;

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
