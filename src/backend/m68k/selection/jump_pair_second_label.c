#include "compiler_abi.h"

int ccm_new_internal_name_id(void);
int jump_pair_second_label(unsigned int labels[2])
{
  if ( !labels[1] )
    labels[1] = ccm_new_internal_name_id();
  return labels[1];
}
