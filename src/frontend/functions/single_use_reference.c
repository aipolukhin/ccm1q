#include "compiler_abi.h"
#include "ir_action_codes.h"

int single_use_reference(unsigned int *item)
{
  int *reference;
  int *only_use;

  if ( !((const SdsSourceStatement *)item)->next &&
       ((const SdsSourceFlowBlock *)((const SdsSourceStatement *)item)->owner_block)->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
    return 0;
  only_use = 0;
  for ( reference = (int *)item[7]; reference; reference = (int *)*reference )
  {
    if ( reference[3] && *((unsigned char *)reference + 38) )
    {
      if ( *((char *)reference + 38) > 1 || only_use )
        return 0;
      only_use = reference;
    }
    if ( !reference[3] && *((unsigned char *)reference + 33) )
    {
      if ( *((unsigned char *)reference + 33) > 1u || only_use )
        return 0;
      only_use = reference;
    }
  }
  return only_use != 0;
}
