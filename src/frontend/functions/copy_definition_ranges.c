#include "compiler_abi.h"
#include "flow_lists.h"

void copy_definition_ranges(SdsSourceFlowBlock *first_block)
{
  for (SdsSourceFlowBlock *block = first_block; block; block = block->next) {
    for (SdsSourceStatement *statement = block->first_statement; statement; statement = statement->next) {
      for (SdsSourceUseRecord *use = statement->first_use; use; use = use->next) {
        if (!use->alias_class) {
          const SdsSourceScopeOwner *owner = use->owner_identity;
          use->variant_binding = owner->first_binding;
          use->invariant_binding = owner->second_binding;
        }
      }
    }
  }
}
