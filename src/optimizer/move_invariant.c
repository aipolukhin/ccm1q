/* The hoisted action inherits word +0x08 from the source item's block. This path copies it
 * without interpreting it. */
#include "compiler_abi.h"
extern int __cdecl item_tree(int);
extern void __cdecl reset_expression_rewrite_state(int);
extern SdsAction *__cdecl bb_iexp_an(int, int, int);
extern unsigned int *__cdecl rebuild_items(unsigned int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_move_invariant_bad_def_chunk[];
extern char str_move_invariant_bad_def[];
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int membership_set_bits;
extern int __cdecl lv_repair_block(int);
extern int __cdecl rd_repair_block(int);
int __cdecl move_invariant(unsigned int *preheader, unsigned int *invariant_item);

int __cdecl move_invariant(unsigned int *preheader, unsigned int *invariant_item)
{
  SdsAction *new_action;
  int *definition;
  unsigned int *index_chunk;
  unsigned int *use_record;
  unsigned int *moved_item;
  int item_expression;

  item_expression = item_tree((int)invariant_item);
  reset_expression_rewrite_state(item_expression);
  new_action = bb_iexp_an((int)preheader, preheader[5], item_expression);
  new_action->inherited_action_word = ((SdsAction *)invariant_item[4])->inherited_action_word;
  moved_item = (unsigned int *)new_action->source_statement;
  *moved_item = *invariant_item;
  rebuild_items(preheader);
  moved_item[7] = invariant_item[7];
  for ( use_record = (unsigned int *)moved_item[7]; use_record; use_record = (unsigned int *)*use_record )
  {
    use_record[1] = moved_item;
    if ( !use_record[3] && use_record[4] && use_record[7] )
    {
      index_chunk = (unsigned int *)use_record[7];
      if ( *index_chunk || index_chunk[1] != 1 )
        ccm_template_error(str_move_invariant_bad_def_chunk);
      for ( definition = *(int **)(use_record[4] + 80); definition && (*((unsigned char *)definition + 20) || definition[1] != index_chunk[2]); definition = (int *)*definition )
        ;
      if ( !definition )
        ccm_template_error(str_move_invariant_bad_def);
      definition[3] = (int)preheader;
      definition[4] = (int)moved_item;
    }
  }
  moved_item[10] = invariant_item[10];
  moved_item[11] = invariant_item[11];
  moved_item[14] = invariant_item[14];
  moved_item[15] = invariant_item[15];
  invariant_item[10] = bv_new(definition_set_bits, 0);
  invariant_item[11] = bv_new(definition_set_bits, 0);
  invariant_item[14] = bv_new(membership_set_bits, 0);
  invariant_item[15] = bv_new(membership_set_bits, 0);
  moved_item[8] = bv_new(definition_set_bits, 0);
  moved_item[9] = bv_new(definition_set_bits, 0);
  moved_item[12] = bv_new(membership_set_bits, 0);
  moved_item[13] = bv_new(membership_set_bits, 0);
  *(unsigned char *)(invariant_item[4] + 21) = 29;
  invariant_item[7] = 0;
  lv_repair_block(invariant_item[3]);
  lv_repair_block((int)preheader);
  rd_repair_block(invariant_item[3]);
  return rd_repair_block((int)preheader);
}
