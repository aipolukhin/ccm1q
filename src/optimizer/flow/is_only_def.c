#include "compiler_abi.h"
#include "flow_lists.h"

unsigned int first_live_use(int);
int ccm_template_error(char *Source);
extern char str_is_only_def[];
extern SdsLoopRecord *current_invariant_loop;
extern char str_is_only_def_2[];
unsigned int bit_exclusive(int, unsigned int bit_index, unsigned int);
int is_only_def(SdsSourceStatement *item)
{
  const SdsSourceUseRecord *definition_use;
  SdsSourceScopeOwner *definition_owner;
  const SdsSourceOwnerIndexChunk *index_chunk;
  const SdsSourceRelatedRecord *related_definition;

  definition_use = (const SdsSourceUseRecord *)first_live_use((int)item);
  if ( !definition_use )
    ccm_template_error(str_is_only_def);
  definition_owner = definition_use->owner_identity;
  for ( related_definition = definition_owner->related_records; related_definition; related_definition = related_definition->next )
  {
    if ( !related_definition->is_free && related_definition->current_context != item && list_contains(current_invariant_loop, (const SdsSourceFlowBlock *)related_definition->saved_context_value) )
      return 0;
  }
  index_chunk = definition_use->record_indices;
  if ( !index_chunk || index_chunk->count != 1 )
    ccm_template_error(str_is_only_def_2);
  return bit_exclusive((int)definition_owner, index_chunk->first_owner_index, (int)current_invariant_loop->entry_block) != 0;
}
