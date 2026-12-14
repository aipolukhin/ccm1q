#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

extern SdsSourceScopeOwner *scope_owner_list;
SdsEventHandleRecord *get_act_handle(unsigned int event_index);
unsigned int *remove_life(unsigned int *, unsigned int *);
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int ccm_template_error(char *source);
extern char str_remove_lives[];
int bv_is_sub_null(unsigned int *, unsigned int *);
int free_bitmap(SdsBitmapChunk *bitmap);

SdsSourceScopeOwner *remove_lives(void)
{
  SdsSourceScopeOwner *owner;
  for (owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
    if (owner->membership_index == (unsigned int)-1)
      continue;

    SdsSourceVariableAnalysis *variable = owner->source_analysis_or_payload;
    if (variable->storage_class != SDS_SYMBOL_SPLIT_OBJECT)
      continue;

    SdsSourceLocationRecord *record = variable->location_records;
    while (record && record->record_class == SDS_SYMBOL_OBJECT_PIECE) {
      SdsSourceLocationRecord *next = record->next;
      unsigned int location_kind = sds_location_kind(record->packed_location);
      if (!(record->flags & SDS_LOCATION_FUNCTION_END)) {
        const SdsEventHandleRecord *handle = get_act_handle(record->event_position);
        const SdsSourceFlowBlock *block = (const SdsSourceFlowBlock *)handle->owner;
        if (location_kind) {
          if (home_unused_by_sources(block, handle, owner, location_kind,
                                     sds_location_value(record->packed_location)))
            record->flags |= SDS_LOCATION_FUNCTION_END;
        } else {
          if (common_binding_of_sources(block, (const SdsSourceStatement *)handle->predecessor, owner))
            record->flags |= SDS_LOCATION_FUNCTION_END;
        }
      }

      if (next && next->record_class == SDS_SYMBOL_OBJECT_PIECE &&
          sds_location_kind(record->packed_location) && record->packed_location == next->packed_location)
        remove_life((unsigned int *)variable, (unsigned int *)next);
      else
        record = next;
    }

    unsigned int location_count = variable->storage_value;
    if (location_count != 1 && location_count != 2)
      continue;

    SdsSourceLocationRecord *first = variable->location_records;
    SdsSourceLocationRecord *last = location_count == 2 ? first->next : first;
    if (location_count == 2 && last->packed_location)
      continue;

    SdsBitmapChunk *bindings = bv_new(statement_count, 0);
    for (const SdsSourceBinding *binding = owner->first_binding; binding;
         binding = binding->next_in_owner_list_candidate) {
      if (!binding->redirect_binding)
        bv_or(bindings, binding->statement_index_bitmap);
    }
    if (variable->lifetime_descriptor &&
        bv_is_sub_null((unsigned int *)variable->lifetime_descriptor->bitmap,
                       (unsigned int *)bindings)) {
      unsigned int location = first->packed_location;
      variable->storage_class = sds_location_kind(location) == SDS_HOME_REGISTER
                             ? SDS_SYMBOL_REGISTER_OBJECT : SDS_SYMBOL_FRAME_OBJECT;
      variable->storage_value = sds_location_value(location);
      if (!location)
        ccm_template_error(str_remove_lives);
      variable->location_records = last->next;
    }
    free_bitmap(bindings);
  }
  return owner;
}
