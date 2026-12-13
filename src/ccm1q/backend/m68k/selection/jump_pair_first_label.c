#include "compiler_abi.h"
extern int ccm_new_internal_name_id();
int __cdecl jump_pair_first_label(int jump_pair);

int __cdecl jump_pair_first_label(int jump_pair)
{
  if ( !*(unsigned int *)jump_pair )
    *(unsigned int *)jump_pair = ccm_new_internal_name_id();
  return *(unsigned int *)jump_pair;
}
