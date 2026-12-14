#include "compiler_abi.h"
#include "ir_action_codes.h"

int single_use_reference(unsigned int *item)
{
  const SdsSourceStatement *statement = (const SdsSourceStatement *)item;
  const SdsSourceRewriteUse *reference;
  const SdsSourceRewriteUse *only_use;

  if ( !statement->next &&
       ((const SdsSourceFlowBlock *)statement->owner_block)->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
    return 0;
  only_use = 0;
  for ( reference = statement->first_use; reference; reference = reference->next )
  {
    if ( reference->alias_class && reference->alias_definition_count )
    {
      if ( (signed char)reference->alias_definition_count > 1 || only_use )
        return 0;
      only_use = reference;
    }
    if ( !reference->alias_class && reference->definition_count )
    {
      if ( reference->definition_count > 1u || only_use )
        return 0;
      only_use = reference;
    }
  }
  return only_use != 0;
}
