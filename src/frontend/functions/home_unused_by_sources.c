#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);

int home_unused_by_sources(const SdsSourceFlowBlock *block, const SdsEventHandleRecord *use,
                           SdsSourceScopeOwner *owner, int home_kind, int home_location)
{
  unsigned char location_class = home_kind == SDS_HOME_REGISTER
      ? SDS_SYMBOL_REGISTER_OBJECT : SDS_SYMBOL_FRAME_OBJECT;

  if (use->predecessor) {
    if (use->scope_event_index == 1)
      return 0;
    const SdsSourceBinding *binding = find_binding_at(owner, use->predecessor->scope_event_index, 1);
    return !binding || binding->location_value != (unsigned int)home_location ||
           binding->location_class != location_class;
  }

  if (!block->neighbor_chunks)
    return 0;
  for (const SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next) {
    for (unsigned int index = 0; index < chunk->count; ++index) {
      const SdsSourceStatement *last = chunk->neighbors[index]->statement_tail;
      const SdsSourceBinding *binding = find_binding_at(owner, last->statement_index, 1);
      if (binding && binding->location_value == (unsigned int)home_location &&
          binding->location_class == location_class)
        return 0;
    }
  }
  return 1;
}
