/* Insert a unique entry block before the loop header, redirect the
 * incoming edges from outside the loop and splice the dominator links. */
#include "compiler_abi.h"
#include "options_file.h"
#include "dominator_links.h"
extern int new_block();
extern int lib_printf(const char *const Format, ...);
extern char str_not_adding_preheader_to_very_fir[];
extern int __cdecl ccm_template_error(char *Source);
extern char str_add_preheader_1[];
extern int __cdecl list_contains(unsigned int *, int);
extern void __cdecl sub_pred(int, int);
extern void __cdecl add_predecessor(int, int);
extern int __cdecl add_predecessors(int, int);
extern int __cdecl rpl_succ(int, int, int);
extern char str_add_preheader_2[];
extern unsigned int block_set_bits;
extern int block_ordinal_count;
extern int __cdecl block_ordinal(int);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern SdsSourceFlowBlock *dominator_root_head;
extern char str_add_preheader[];
extern void __cdecl mark_tree_bit(int, unsigned int bit_index);
extern unsigned int definition_set_bits;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int membership_set_bits;
extern unsigned int *__cdecl add_member(int, int, char);
int __cdecl add_preheader(int *first_block, int *loop_record);

int __cdecl add_preheader(int *first_block, int *loop_record)
{
  int outer_header;
  int in_index;
  int moved_pred;
  int move_index;
  int outside_pred;
  int pred_index;
  int jump_from;
  int header;
  int parent_view;
  SdsBitmapChunk *record_in;
  SdsBitmapChunk *variable_in;
  int *chain_predecessor;
  int **pred_chunk;
  int **move_chunk;
  int **in_chunk;
  int outer_loop;
  int first_item;
  int first_item_view;
  int preheader;
  int tree_parent;
  SdsSourceFlowBlock *tree_child;

  preheader = new_block();
  *(unsigned int *)(preheader + 28) = *(unsigned int *)(*(unsigned int *)(preheader + 20) + 12);
  *(unsigned int *)(preheader + 24) = *(unsigned int *)(preheader + 28);
  header = loop_record[3];
  if ( (int *)header == first_block )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_not_adding_preheader_to_very_fir);
    return 0;
  }
  else
  {
    for ( chain_predecessor = first_block; chain_predecessor && *chain_predecessor != header; chain_predecessor = (int *)*chain_predecessor )
      ;
    if ( !chain_predecessor )
      ccm_template_error(str_add_preheader_1);
    if ( (*(unsigned char *)(header + 4) & 2) != 0 && list_contains(loop_record, (int)chain_predecessor) )
    {
      jump_from = 0;
      for ( pred_chunk = *(int ***)(header + 96); !jump_from && pred_chunk; pred_chunk = (int **)*pred_chunk )
      {
        for ( pred_index = 0; !jump_from && *((unsigned short *)pred_chunk + 2) > pred_index; ++pred_index )
        {
          outside_pred = (int)pred_chunk[pred_index + 2];
          if ( !list_contains(loop_record, outside_pred)
            && (*(unsigned char *)(outside_pred + 36) == 2 || *(unsigned char *)(outside_pred + 36) == 7 && list_contains(loop_record, *(unsigned int *)outside_pred)) )
          {
            jump_from = outside_pred;
            *(unsigned int *)preheader = *(unsigned int *)outside_pred;
            *(unsigned int *)outside_pred = preheader;
            *(unsigned char *)(outside_pred + 36) = 1;
            *(unsigned char *)(preheader + 36) = 2;
            *(unsigned int *)(preheader + 40) = header;
            pred_chunk[pred_index + 2] = (int *)outside_pred;
          }
        }
      }
      if ( !jump_from )
        return 0;
    }
    else
    {
      *chain_predecessor = preheader;
      *(unsigned int *)preheader = header;
    }
    *(unsigned int *)(preheader + 4) = *(unsigned int *)(header + 4);
    *(unsigned int *)(preheader + 4) |= 2u;
    for ( move_chunk = *(int ***)(header + 96); move_chunk; move_chunk = (int **)*move_chunk )
    {
      move_index = 0;
      while ( *((unsigned short *)move_chunk + 2) > move_index )
      {
        moved_pred = (int)move_chunk[move_index + 2];
        if ( list_contains(loop_record, moved_pred) )
        {
          ++move_index;
        }
        else
        {
          sub_pred(header, moved_pred);
          add_predecessor(preheader, moved_pred);
          if ( rpl_succ(moved_pred, header, preheader) )
          {
            add_predecessors(header, -1);
            add_predecessors(preheader, 1);
          }
        }
      }
    }
    add_predecessor(header, preheader);
    if ( block_set_bits <= block_ordinal_count )
      ccm_template_error(str_add_preheader_2);
    *(unsigned int *)(preheader + 60) = block_ordinal(preheader);
    *(unsigned int *)(preheader + 72) = *(unsigned int *)(header + 72);
    *(unsigned int *)(preheader + 68) = *(unsigned int *)(header + 68);
    *(unsigned int *)(header + 68) = preheader;
    *(unsigned int *)(preheader + 64) = header;
    if ( *(unsigned int *)(preheader + 68) )
      *(unsigned int *)(*(unsigned int *)(preheader + 68) + 64) = preheader;
    *(unsigned int *)(preheader + 92) = bv_new(block_set_bits, 0);
    bv_cpy(*(SdsBitmapChunk **)(preheader + 92), *(const SdsBitmapChunk **)(header + 92));
    bv_set(*(SdsBitmapChunk **)(preheader + 92), *(unsigned int *)(header + 60), 0);
    *(unsigned int *)(preheader + 76) = *(unsigned int *)(header + 76);
    *(unsigned int *)(preheader + 80) = header;
    *(unsigned int *)(preheader + 84) = *(unsigned int *)(header + 84);
    *(unsigned int *)(header + 76) = preheader;
    *(unsigned int *)(header + 84) = 0;
    tree_parent = *(unsigned int *)(preheader + 76);
    if ( tree_parent )
    {
      parent_view = *(unsigned int *)(preheader + 76);
      tree_child = *(SdsSourceFlowBlock **)(tree_parent + 80);
    }
    else
    {
      tree_child = dominator_root_head;
      parent_view = 0;
    }
    if ( (SdsSourceFlowBlock *)header == tree_child )
    {
      if ( parent_view )
        /* The parent's first dominator child is the header being replaced. */
        *(unsigned int *)(parent_view + 0x50) = preheader;
      else
        dominator_root_head = (SdsSourceFlowBlock *)preheader;
    }
    else
    {
      while ( tree_child && (SdsSourceFlowBlock *)header != tree_child->next_dominator_sibling )
        tree_child = tree_child->next_dominator_sibling;
      if ( !tree_child )
        ccm_template_error(str_add_preheader);
      tree_child->next_dominator_sibling = (SdsSourceFlowBlock *)preheader;
    }
    *(unsigned int *)(preheader + 88) = *(unsigned int *)(header + 88) - 1;
    mark_tree_bit(preheader, *(unsigned int *)(preheader + 60));
    *(unsigned int *)(preheader + 100) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(preheader + 108) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(preheader + 112) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(preheader + 104) = bv_new(definition_set_bits, 0);
    record_in = *(SdsBitmapChunk **)(preheader + 100);
    for ( in_chunk = *(int ***)(preheader + 96); in_chunk; in_chunk = (int **)*in_chunk )
    {
      for ( in_index = 0; *((unsigned short *)in_chunk + 2) > in_index; ++in_index )
        bv_or(record_in, (const SdsBitmapChunk *)in_chunk[in_index + 2][26]);
    }
    bv_cpy(*(SdsBitmapChunk **)(preheader + 104), record_in);
    first_item = *(unsigned int *)(preheader + 24);
    *(unsigned int *)(first_item + 32) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(first_item + 40) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(first_item + 44) = bv_new(definition_set_bits, 0);
    *(unsigned int *)(first_item + 36) = bv_new(definition_set_bits, 0);
    bv_cpy(*(SdsBitmapChunk **)(first_item + 32), record_in);
    bv_cpy(*(SdsBitmapChunk **)(first_item + 36), record_in);
    *(unsigned int *)(preheader + 116) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(preheader + 124) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(preheader + 128) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(preheader + 120) = bv_new(membership_set_bits, 0);
    variable_in = *(SdsBitmapChunk **)(preheader + 116);
    bv_cpy(variable_in, *(const SdsBitmapChunk **)(header + 116));
    bv_cpy(*(SdsBitmapChunk **)(preheader + 120), variable_in);
    first_item_view = *(unsigned int *)(preheader + 24);
    *(unsigned int *)(first_item_view + 48) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(first_item_view + 56) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(first_item_view + 60) = bv_new(membership_set_bits, 0);
    *(unsigned int *)(first_item_view + 52) = bv_new(membership_set_bits, 0);
    bv_cpy(*(SdsBitmapChunk **)(first_item_view + 48), variable_in);
    bv_cpy(*(SdsBitmapChunk **)(first_item_view + 52), variable_in);
    outer_loop = *loop_record;
    *(unsigned int *)(preheader + 136) = *loop_record;
    if ( outer_loop )
      *(unsigned int *)(preheader + 140) = *(unsigned int *)(outer_loop + 20);
    while ( outer_loop )
    {
      outer_header = *(unsigned int *)(outer_loop + 12);
      if ( header == outer_header )
      {
        add_member(outer_loop, outer_header, *(unsigned char *)(outer_loop + 24));
        *(unsigned int *)(outer_loop + 12) = preheader;
        *(unsigned char *)(outer_loop + 24) = 0;
      }
      else
      {
        add_member(outer_loop, preheader, 0);
      }
      outer_loop = *(unsigned int *)outer_loop;
    }
    return preheader;
  }
}
