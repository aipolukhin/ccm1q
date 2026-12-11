/* 00410eb7 bv_and (READ: bit vector AND (strings bv_and - ...)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_and_svect_004a1f78[] __asm__("s_bv_and_-_svect_004a1f78");
extern char str_bv_and_count_004a1f88[] __asm__("s_bv_and_-_count_004a1f88");
extern char str_bv_and_dvect_004a1f98[] __asm__("s_bv_and_-_dvect_004a1f98");
void __cdecl bv_and(_DWORD *destination_chunk, int *source_chunk) __asm__("FUN_00410eb7");

void __cdecl bv_and(_DWORD *destination_chunk, int *source_chunk)
{
  unsigned int word_index; // [esp+Ch] [ebp-Ch]

  while ( destination_chunk )
  {
    if ( !source_chunk )
      ccm_template_error(str_bv_and_svect_004a1f78);
    if ( destination_chunk[1] != source_chunk[1] )
      ccm_template_error(str_bv_and_count_004a1f88);
    for ( word_index = 0; destination_chunk[1] > word_index; ++word_index )
      destination_chunk[word_index + 2] &= source_chunk[word_index + 2];
    destination_chunk = (_DWORD *)*destination_chunk;
    source_chunk = (int *)*source_chunk;
  }
  if ( source_chunk )
    ccm_template_error(str_bv_and_dvect_004a1f98);
}
