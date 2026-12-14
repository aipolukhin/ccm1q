/* Move the action and its definition records into the loop preheader. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

int item_tree(int);
SdsAction *bb_iexp_an(int, int, int);
unsigned int *rebuild_items(unsigned int *);
extern char str_move_invariant_bad_def_chunk[];
extern char str_move_invariant_bad_def[];
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int membership_set_bits;
int lv_repair_block(int);
int rd_repair_block(int);
int move_invariant(SdsSourceFlowBlock *preheader, SdsSourceStatement *invariant_item)
{
  SdsAction *new_action;
  SdsSourceRelatedRecord *definition;
  SdsSourceOwnerIndexChunk *index_chunk;
  SdsSourceUseRecord *use_record;
  SdsSourceStatement *moved_item;
  int item_expression;

  item_expression = item_tree((int)invariant_item);
  reset_expression_rewrite_state((SdsExpression *)item_expression);
  new_action = bb_iexp_an((int)preheader, (int)preheader->last_action, item_expression);
  new_action->inherited_action_word = ((const SdsAction *)invariant_item->action_or_context)->inherited_action_word;
  moved_item = new_action->source_statement;
  moved_item->diagnostic_position = invariant_item->diagnostic_position;
  rebuild_items((unsigned int *)preheader);
  moved_item->first_use = invariant_item->first_use;
  for ( use_record = moved_item->first_use; use_record; use_record = use_record->next )
  {
    use_record->context_handle = moved_item;
    if ( !use_record->alias_class && use_record->owner_identity && use_record->record_indices )
    {
      index_chunk = use_record->record_indices;
      if ( index_chunk->next || index_chunk->count != 1 )
        report_internal_error(str_move_invariant_bad_def_chunk);
      SdsSourceScopeOwner *owner = use_record->owner_identity;
      for ( definition = owner->related_records;
            definition && (definition->is_free || definition->record_index != index_chunk->indices[0]);
            definition = definition->next )
        ;
      if ( !definition )
        report_internal_error(str_move_invariant_bad_def);
      definition->saved_context_value = (unsigned int)preheader;
      definition->current_context = moved_item;
    }
  }
  moved_item->generated_definitions = invariant_item->generated_definitions;
  moved_item->killed_definitions = invariant_item->killed_definitions;
  moved_item->live_gen = invariant_item->live_gen;
  moved_item->live_kill = invariant_item->live_kill;
  invariant_item->generated_definitions = bv_new(definition_set_bits, 0);
  invariant_item->killed_definitions = bv_new(definition_set_bits, 0);
  invariant_item->live_gen = bv_new(membership_set_bits, 0);
  invariant_item->live_kill = bv_new(membership_set_bits, 0);
  moved_item->reaching_definitions_in = bv_new(definition_set_bits, 0);
  moved_item->reaching_definitions_out = bv_new(definition_set_bits, 0);
  moved_item->live_in = bv_new(membership_set_bits, 0);
  moved_item->live_out = bv_new(membership_set_bits, 0);
  ((SdsAction *)invariant_item->action_or_context)->kind = SDS_ACTION_ELIDED_EXPRESSION;
  invariant_item->first_use = 0;
  lv_repair_block((int)invariant_item->owner_block);
  lv_repair_block((int)preheader);
  rd_repair_block((int)invariant_item->owner_block);
  return rd_repair_block((int)preheader);
}
