#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_sub_svect[];
extern char str_bv_sub_count[];
extern char str_bv_sub_dvect[];
void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);

void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int i;

  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_sub_svect);
    if ( destination->word_count != source->word_count )
      ccm_template_error(str_bv_sub_count);
    for ( i = 0; destination->word_count > i; ++i )
      *(&destination->first_word + i) &= ~*(&source->first_word + i);
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_sub_dvect);
}
