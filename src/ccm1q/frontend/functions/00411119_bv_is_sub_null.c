/* 00411119 bv_is_sub_null (BINARY_PREFIX: strings bv_is_sub_null - dvect (bv_sub - ... shared with 0041105a)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_sub_svect_004a2008[] __asm__("s_bv_sub_-_svect_004a2008");
extern char str_bv_sub_count_004a2018[] __asm__("s_bv_sub_-_count_004a2018");
extern char str_bv_is_sub_null_dvect[] __asm__("s_bv_is_sub_null_-_dvect_004a2028");
int __cdecl bv_is_sub_null(_DWORD *subset_chunk, _DWORD *superset_chunk) __asm__("FUN_00411119");

int __cdecl bv_is_sub_null(_DWORD *subset_chunk, _DWORD *superset_chunk)
{
  unsigned int word_index; // [esp+Ch] [ebp-Ch]

  while ( subset_chunk )
  {
    if ( !superset_chunk )
      ccm_template_error(str_bv_sub_svect_004a2008);
    if ( subset_chunk[1] != superset_chunk[1] )
      ccm_template_error(str_bv_sub_count_004a2018);
    for ( word_index = 0; subset_chunk[1] > word_index; ++word_index )
    {
      if ( (~superset_chunk[word_index + 2] & subset_chunk[word_index + 2]) != 0 )
        return 0;
    }
    subset_chunk = (_DWORD *)*subset_chunk;
    superset_chunk = (_DWORD *)*superset_chunk;
  }
  if ( superset_chunk )
    ccm_template_error(str_bv_is_sub_null_dvect);
  return 1;
}
