#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_and_svect[];
extern char str_bv_and_count[];
extern char str_bv_and_dvect[];
void __cdecl bv_and(unsigned int *destination_chunk, int *source_chunk);

void __cdecl bv_and(unsigned int *destination_chunk, int *source_chunk)
{
  unsigned int word_index;

  while ( destination_chunk )
  {
    if ( !source_chunk )
      ccm_template_error(str_bv_and_svect);
    if ( destination_chunk[1] != source_chunk[1] )
      ccm_template_error(str_bv_and_count);
    for ( word_index = 0; destination_chunk[1] > word_index; ++word_index )
      destination_chunk[word_index + 2] &= source_chunk[word_index + 2];
    destination_chunk = (unsigned int *)*destination_chunk;
    source_chunk = (int *)*source_chunk;
  }
  if ( source_chunk )
    ccm_template_error(str_bv_and_dvect);
}
