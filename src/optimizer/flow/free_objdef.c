#include "compiler_abi.h"
#include "object_uses.h"
#include "driver_diagnostics.h"

extern char str_free_objdef[];
void free_objdef(const SdsSourceScopeOwner *owner, unsigned int definition_index)
{
  SdsSourceRelatedRecord *definition;

  for ( definition = owner->related_records; definition && (definition->is_free || definition->record_index != definition_index); definition = definition->next )
    ;
  if ( !definition )
    report_internal_error(str_free_objdef);
  definition->is_free = 1;
}
