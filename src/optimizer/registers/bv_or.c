#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_or_svect[];
extern char str_bv_or_count[];
extern char str_bv_or_dvect[];
void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);

void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int i;
  unsigned int word_count;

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
