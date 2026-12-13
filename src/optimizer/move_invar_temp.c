/* Insert a temporary assignment before redirecting the invariant use. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "flow_lists.h"

int item_tree(int);
extern char temporaries_closed;
SdsExpression *make_temporary(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_move_invar_temp[];
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
void reset_expression_rewrite_state(int);
SdsAction *bb_iexp_an(int, int, int);
unsigned int *rebuild_items(unsigned int *);
int refind_item_objects(void *, SdsExpression *);
extern char str_move_invar_temp_bad_def_chunk[];
extern char str_move_invar_temp_bad_vndx[];
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern char str_move_invar_temp_no_def[];
extern unsigned int membership_set_bits;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_clear(SdsBitmapChunk *destination);
int lv_repair_block(int);
int rd_repair_block(int);
int move_invar_temp(SdsSourceFlowBlock *preheader, SdsSourceStatement *invariant_item)
{
  SdsExpression *temporary_lvalue;
  SdsAction *assignment_action;
  SdsBitmapChunk *reaching_definitions_in;
  SdsBitmapChunk *reaching_definitions_out;
  SdsBitmapChunk *live_variables_in;
  SdsBitmapChunk *live_variables_out;
  SdsBitmapChunk *generated_definitions;
  SdsBitmapChunk *killed_definitions;
  SdsBitmapChunk *local_uses;
  SdsBitmapChunk *local_definitions;
  unsigned int high_word_or_right;
  SdsSourceRelatedRecord *related;
  SdsBitmapChunk *related_mask;
  SdsSourceScopeOwner *use_owner;
  SdsSourceOwnerIndexChunk *index_chunk;
  SdsSourceUseRecord *new_use;
  SdsExpression *temporary;
  SdsSourceStatement *temp_item;
  SdsExpression *item_expression;
  SdsTypeHeader item_type;
  unsigned int bit_index;
  SdsExpression *new_assign;
  unsigned int record_index;
  char closed_before;

  item_expression = (SdsExpression *)item_tree((int)invariant_item);
  item_type = item_expression->type_header;
  closed_before = temporaries_closed;
  temporaries_closed = 0;
  temporary = make_temporary(&item_type);
  temporaries_closed = closed_before;
  if ( item_expression->opcode != EXPR_ASSIGN )
    ccm_template_error(str_move_invar_temp);
  high_word_or_right = item_expression->high_word_or_right;
  temporary_lvalue = copy_expression_tree((unsigned int *)temporary);
  new_assign = make_node(EXPR_ASSIGN, (unsigned int)temporary_lvalue, high_word_or_right, (unsigned int *)&item_type);
  item_expression->high_word_or_right = (unsigned int)temporary;
  reset_expression_rewrite_state((int)new_assign);
  assignment_action = bb_iexp_an((int)invariant_item->owner_block, (int)invariant_item->action_or_context, (int)new_assign);
  assignment_action->inherited_action_word = ((const SdsAction *)invariant_item->action_or_context)->inherited_action_word;
  temp_item = assignment_action->source_statement;
  temp_item->diagnostic_position = invariant_item->diagnostic_position;
  rebuild_items((unsigned int *)invariant_item->owner_block);
  refind_item_objects(temp_item, new_assign);
  refind_item_objects(invariant_item, item_expression);
  for ( new_use = temp_item->first_use; new_use; new_use = new_use->next )
  {
    if ( new_use->alias_class || !new_use->owner_identity || !new_use->record_indices )
      continue;

    index_chunk = new_use->record_indices;
    if ( index_chunk->next || index_chunk->count != 1 )
      ccm_template_error(str_move_invar_temp_bad_def_chunk);
    record_index = index_chunk->first_owner_index;
    use_owner = new_use->owner_identity;
    bit_index = use_owner->membership_index;
    if ( bit_index == (unsigned int)-1 )
      ccm_template_error(str_move_invar_temp_bad_vndx);
    if ( use_owner->related_records && !use_owner->related_record_mask )
      use_owner->related_record_mask = bv_new(definition_set_bits, 0);
    related_mask = use_owner->related_record_mask;
    for ( related = use_owner->related_records; related; related = related->next )
    {
      if ( !related->is_free )
        bv_set(related_mask, related->record_index, 1);
    }
    break;
  }
  if ( !new_use )
    ccm_template_error(str_move_invar_temp_no_def);
  reaching_definitions_in = bv_new(definition_set_bits, 0);
  temp_item->reaching_definitions_in = reaching_definitions_in;
  reaching_definitions_out = bv_new(definition_set_bits, 0);
  temp_item->reaching_definitions_out = reaching_definitions_out;
  live_variables_in = bv_new(membership_set_bits, 0);
  temp_item->live_in = live_variables_in;
  live_variables_out = bv_new(membership_set_bits, 0);
  temp_item->live_out = live_variables_out;
  generated_definitions = bv_new(definition_set_bits, 0);
  temp_item->generated_definitions = generated_definitions;
  killed_definitions = bv_new(definition_set_bits, 0);
  temp_item->killed_definitions = killed_definitions;
  local_uses = bv_new(membership_set_bits, 0);
  temp_item->live_gen = local_uses;
  local_definitions = bv_new(membership_set_bits, 0);
  temp_item->live_kill = local_definitions;
  bv_cpy(temp_item->live_gen, invariant_item->live_gen);
  bv_clear(invariant_item->live_gen);
  bv_set(invariant_item->live_gen, bit_index, 1);
  bv_set(temp_item->live_kill, bit_index, 1);
  bv_set(temp_item->generated_definitions, record_index, 1);
  lv_repair_block((int)invariant_item->owner_block);
  rd_repair_block((int)invariant_item->owner_block);
  return move_invariant(preheader, temp_item);
}
