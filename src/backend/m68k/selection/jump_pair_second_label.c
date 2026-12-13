#include "compiler_abi.h"
extern int ccm_new_internal_name_id();
int __cdecl jump_pair_second_label(int jump_pair);

int __cdecl jump_pair_second_label(int jump_pair)
{
  if ( !*(unsigned int *)(jump_pair + 4) )
    *(unsigned int *)(jump_pair + 4) = ccm_new_internal_name_id();
  return *(unsigned int *)(jump_pair + 4);
}
