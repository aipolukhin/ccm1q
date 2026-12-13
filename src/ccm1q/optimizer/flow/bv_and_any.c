#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_and_svect_3[];
extern char str_bv_and_count_3[];
extern char str_bv_and_dvect_3[];
int __cdecl bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source);

int __cdecl bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int word_index;
  int has_nonzero_word;

  has_nonzero_word = 0;
  while ( destination )
  {
    if ( !source )
      ccm_template_error(str_bv_and_svect_3);
    if ( destination->word_count != source->word_count )
      ccm_template_error(str_bv_and_count_3);
    for ( word_index = 0; destination->word_count > word_index; ++word_index )
    {
      *(&destination->first_word + word_index) &= *(&source->first_word + word_index);
      if ( *(&destination->first_word + word_index) )
        has_nonzero_word |= 1u;
    }
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    ccm_template_error(str_bv_and_dvect_3);
  return has_nonzero_word;
}
