#include "compiler_abi.h"
#include "flow_lists.h"

SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);

SdsSourceBinding *common_binding_of_sources(const SdsSourceFlowBlock *block,
                                            const SdsSourceStatement *preceding,
                                            SdsSourceScopeOwner *owner)
{
  if (preceding)
    return find_binding_at(owner, preceding->statement_index, 1);

  int first = 1;
  SdsSourceBinding *common = 0;
  for (const SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next) {
    for (unsigned int index = 0; index < chunk->count; ++index) {
      const SdsSourceFlowBlock *source = chunk->neighbors[index];
      SdsSourceBinding *binding = find_binding_at(owner, source->statement_tail->statement_index, 1);
      if (!binding && source == block)
        continue;
      if (first) {
        common = binding;
        first = 0;
      } else if (!common || !binding || common->location_value != binding->location_value ||
                 common->location_class != binding->location_class) {
        return 0;
      }
    }
  }
  return common;
}
