/* The temporary assignment action copies +0x08 from the original item context before rewiring the
 * invariant. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl item_tree(int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char temporaries_closed;
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_move_invar_temp[];
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern void __cdecl reset_expression_rewrite_state(int);
extern SdsAction *__cdecl bb_iexp_an(int, int, int);
extern unsigned int *__cdecl rebuild_items(unsigned int *);
extern int __cdecl refind_item_objects(void *, SdsExpression *);
extern char str_move_invar_temp_bad_def_chunk[];
extern char str_move_invar_temp_bad_vndx[];
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern char str_move_invar_temp_no_def[];
extern unsigned int membership_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern int __cdecl lv_repair_block(int);
extern int __cdecl rd_repair_block(int);
extern int __cdecl move_invariant(unsigned int *, unsigned int *);
int __cdecl move_invar_temp(unsigned int *preheader, unsigned int *invariant_item);

int __cdecl move_invar_temp(unsigned int *preheader, unsigned int *invariant_item)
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
  int *related;
  SdsBitmapChunk *related_mask;
  int owner_view;
  int use_owner;
  unsigned int *index_chunk;
  unsigned int *new_use;
  SdsExpression *temporary;
  unsigned int *temp_item;
  SdsExpression *item_expression;
  SdsTypeHeader item_type;
  unsigned int bit_index;
  unsigned int *item_view;
  SdsExpression *new_assign;
  unsigned int record_index;
  unsigned int *use_view;
  char closed_before;

  item_expression = (SdsExpression *)item_tree((int)invariant_item);
  copy_words8(&item_type, item_expression);
  closed_before = temporaries_closed;
  temporaries_closed = 0;
  temporary = make_temporary(&item_type);
  temporaries_closed = closed_before;
  if ( item_expression->opcode != EXPR_ASSIGN )
    ccm_template_error(str_move_invar_temp);
  high_word_or_right = item_expression->high_word_or_right;
  temporary_lvalue = copy_expression_tree(temporary);
  new_assign = make_node(EXPR_ASSIGN, (unsigned int)temporary_lvalue, high_word_or_right, &item_type);
  item_expression->high_word_or_right = (unsigned int)temporary;
  reset_expression_rewrite_state((int)new_assign);
  assignment_action = bb_iexp_an(invariant_item[3], invariant_item[4], (int)new_assign);
  assignment_action->inherited_action_word = ((SdsAction *)invariant_item[4])->inherited_action_word;
  temp_item = (unsigned int *)assignment_action->source_statement;
  *temp_item = *invariant_item;
  rebuild_items((unsigned int *)invariant_item[3]);
  refind_item_objects(temp_item, new_assign);
  refind_item_objects(invariant_item, item_expression);
  for ( new_use = (unsigned int *)temp_item[7]; new_use; new_use = (unsigned int *)*use_view )
  {
    use_view = new_use;
    if ( !new_use[3] && use_view[4] && use_view[7] )
    {
      index_chunk = (unsigned int *)use_view[7];
      if ( *index_chunk || index_chunk[1] != 1 )
        ccm_template_error(str_move_invar_temp_bad_def_chunk);
      record_index = index_chunk[2];
      bit_index = *(unsigned int *)(use_view[4] + 32);
      if ( bit_index == -1 )
        ccm_template_error(str_move_invar_temp_bad_vndx);
      use_owner = use_view[4];
      owner_view = use_owner;
      if ( *(unsigned int *)(use_owner + 80) && !*(unsigned int *)(use_owner + 84) )
      {
        owner_view = use_view[4];
        *(unsigned int *)(use_owner + 84) = bv_new(definition_set_bits, 0);
      }
      related_mask = *(SdsBitmapChunk **)(owner_view + 84);
      for ( related = *(int **)(owner_view + 80); related; related = (int *)*related )
      {
        if ( !*((unsigned char *)related + 20) )
          bv_set(related_mask, related[1], 1);
      }
      break;
    }
  }
  if ( !new_use )
    ccm_template_error(str_move_invar_temp_no_def);
  item_view = temp_item;
  reaching_definitions_in = bv_new(definition_set_bits, 0);
  item_view[8] = reaching_definitions_in;
  reaching_definitions_out = bv_new(definition_set_bits, 0);
  item_view[9] = reaching_definitions_out;
  live_variables_in = bv_new(membership_set_bits, 0);
  item_view[12] = live_variables_in;
  live_variables_out = bv_new(membership_set_bits, 0);
  item_view[13] = live_variables_out;
  generated_definitions = bv_new(definition_set_bits, 0);
  item_view[10] = generated_definitions;
  killed_definitions = bv_new(definition_set_bits, 0);
  item_view[11] = killed_definitions;
  local_uses = bv_new(membership_set_bits, 0);
  item_view[14] = local_uses;
  local_definitions = bv_new(membership_set_bits, 0);
  item_view[15] = local_definitions;
  bv_cpy((SdsBitmapChunk *)item_view[14], (const SdsBitmapChunk *)invariant_item[14]);
  bv_clear((SdsBitmapChunk *)invariant_item[14]);
  bv_set((SdsBitmapChunk *)invariant_item[14], bit_index, 1);
  bv_set((SdsBitmapChunk *)temp_item[15], bit_index, 1);
  bv_set((SdsBitmapChunk *)temp_item[10], record_index, 1);
  lv_repair_block(invariant_item[3]);
  rd_repair_block(invariant_item[3]);
  return move_invariant(preheader, temp_item);
}
