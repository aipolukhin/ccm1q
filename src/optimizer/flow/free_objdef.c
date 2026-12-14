#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_free_objdef[];
int *free_objdef(int owner_address, int definition_index)
{
  const SdsSourceScopeOwner *owner = (const SdsSourceScopeOwner *)owner_address;
  SdsSourceRelatedRecord *definition;

  for ( definition = owner->related_records; definition && (definition->is_free || definition->record_index != (unsigned int)definition_index); definition = definition->next )
    ;
  if ( !definition )
    ccm_template_error(str_free_objdef);
  definition->is_free = 1;
  return (int *)definition;
}
