#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bv_sub_svect_3[];
extern char str_bv_sub_count_3[];
extern char str_bv_is_sub_null_dvect[];
int __cdecl bv_is_sub_null(unsigned int *subset_chunk, unsigned int *superset_chunk);

int __cdecl bv_is_sub_null(unsigned int *subset_chunk, unsigned int *superset_chunk)
{
  unsigned int word_index;

  while ( subset_chunk )
  {
    if ( !superset_chunk )
      ccm_template_error(str_bv_sub_svect_3);
    if ( subset_chunk[1] != superset_chunk[1] )
      ccm_template_error(str_bv_sub_count_3);
    for ( word_index = 0; subset_chunk[1] > word_index; ++word_index )
    {
      if ( (~superset_chunk[word_index + 2] & subset_chunk[word_index + 2]) != 0 )
        return 0;
    }
    subset_chunk = (unsigned int *)*subset_chunk;
    superset_chunk = (unsigned int *)*superset_chunk;
  }
  if ( superset_chunk )
    ccm_template_error(str_bv_is_sub_null_dvect);
  return 1;
}
