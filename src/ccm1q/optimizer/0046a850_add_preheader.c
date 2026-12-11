/* 0046a850. Insert a unique entry block before the loop header, redirect the
 * incoming edges from outside the loop and splice the dominator links. */
#include "ccm1q_raw.h"
#include "dominator_links.h"
extern int new_block() __asm__("FUN_004079d5");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_not_adding_preheader_to_very_fir[] __asm__("s_Not_adding_preheader_to_very_fir_004ac9e0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_add_preheader_1[] __asm__("s_add_preheader-1_004aca0c");
extern int __cdecl list_contains(_DWORD *, int) __asm__("FUN_00453dc3");
extern void __cdecl sub_pred(int, int) __asm__("FUN_0046a54f");
extern void __cdecl add_predecessor(int, int) __asm__("FUN_0046a3f2");
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
extern int __cdecl rpl_succ(int, int, int) __asm__("FUN_0046b098");
extern char str_add_preheader_2[] __asm__("s_add_preheader-2_004aca1c");
extern unsigned int block_set_bits __asm__("DAT_004bd63c");
extern int block_ordinal_count __asm__("DAT_004bd65c");
extern int __cdecl block_ordinal(int) __asm__("FUN_0044949d");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern SdsSourceFlowBlockCandidate *dominator_root_head __asm__("DAT_004bd6f0");
extern char str_add_preheader[] __asm__("s_add_preheader_004aca2c");
extern void __cdecl mark_tree_bit(int, unsigned int bit_index) __asm__("FUN_0046b2c1");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern _DWORD *__cdecl add_member(int, int, char) __asm__("FUN_00453c3c");
int __cdecl add_preheader(int *first_block, int *loop_record) __asm__("FUN_0046a850");

int __cdecl add_preheader(int *first_block, int *loop_record)
{
  int outer_header; // [esp+14h] [ebp-60h]
  int in_index; // [esp+18h] [ebp-5Ch]
  int moved_pred; // [esp+24h] [ebp-50h]
  int move_index; // [esp+28h] [ebp-4Ch]
  int outside_pred; // [esp+30h] [ebp-44h]
  int pred_index; // [esp+34h] [ebp-40h]
  int jump_from; // [esp+3Ch] [ebp-38h]
  int header; // [esp+48h] [ebp-2Ch]
  int parent_view; // [esp+4Ch] [ebp-28h]
  SdsBitmapChunkCandidate *record_in; // [esp+50h] [ebp-24h]
  SdsBitmapChunkCandidate *variable_in; // [esp+50h] [ebp-24h]
  int *chain_predecessor; // [esp+54h] [ebp-20h]
  int **pred_chunk; // [esp+5Ch] [ebp-18h]
  int **move_chunk; // [esp+5Ch] [ebp-18h]
  int **in_chunk; // [esp+5Ch] [ebp-18h]
  int outer_loop; // [esp+60h] [ebp-14h]
  int first_item; // [esp+64h] [ebp-10h]
  int first_item_view; // [esp+64h] [ebp-10h]
  int preheader; // [esp+68h] [ebp-Ch]
  int tree_parent; // [esp+70h] [ebp-4h]
  SdsSourceFlowBlockCandidate *tree_child; // [esp+70h] [ebp-4h]

  preheader = new_block();
  *(_DWORD *)(preheader + 28) = *(_DWORD *)(*(_DWORD *)(preheader + 20) + 12);
  *(_DWORD *)(preheader + 24) = *(_DWORD *)(preheader + 28);
  header = loop_record[3];
  if ( (int *)header == first_block )
  {
    if ( opt_5b_function_dump )
      lib_printf(str_not_adding_preheader_to_very_fir);
    return 0;
  }
  else
  {
    for ( chain_predecessor = first_block; chain_predecessor && *chain_predecessor != header; chain_predecessor = (int *)*chain_predecessor )
      ;
    if ( !chain_predecessor )
      ccm_template_error(str_add_preheader_1);
    if ( (*(_BYTE *)(header + 4) & 2) != 0 && list_contains(loop_record, (int)chain_predecessor) )
    {
      jump_from = 0;
      for ( pred_chunk = *(int ***)(header + 96); !jump_from && pred_chunk; pred_chunk = (int **)*pred_chunk )
      {
        for ( pred_index = 0; !jump_from && *((unsigned __int16 *)pred_chunk + 2) > pred_index; ++pred_index )
        {
          outside_pred = (int)pred_chunk[pred_index + 2];
          if ( !list_contains(loop_record, outside_pred)
            && (*(_BYTE *)(outside_pred + 36) == 2 || *(_BYTE *)(outside_pred + 36) == 7 && list_contains(loop_record, *(_DWORD *)outside_pred)) )
          {
            jump_from = outside_pred;
            *(_DWORD *)preheader = *(_DWORD *)outside_pred;
            *(_DWORD *)outside_pred = preheader;
            *(_BYTE *)(outside_pred + 36) = 1;
            *(_BYTE *)(preheader + 36) = 2;
            *(_DWORD *)(preheader + 40) = header;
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
      *(_DWORD *)preheader = header;
    }
    *(_DWORD *)(preheader + 4) = *(_DWORD *)(header + 4);
    *(_DWORD *)(preheader + 4) |= 2u;
    for ( move_chunk = *(int ***)(header + 96); move_chunk; move_chunk = (int **)*move_chunk )
    {
      move_index = 0;
      while ( *((unsigned __int16 *)move_chunk + 2) > move_index )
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
    *(_DWORD *)(preheader + 60) = block_ordinal(preheader);
    *(_DWORD *)(preheader + 72) = *(_DWORD *)(header + 72);
    *(_DWORD *)(preheader + 68) = *(_DWORD *)(header + 68);
    *(_DWORD *)(header + 68) = preheader;
    *(_DWORD *)(preheader + 64) = header;
    if ( *(_DWORD *)(preheader + 68) )
      *(_DWORD *)(*(_DWORD *)(preheader + 68) + 64) = preheader;
    *(_DWORD *)(preheader + 92) = bv_new(block_set_bits, 0);
    bv_cpy(*(SdsBitmapChunkCandidate **)(preheader + 92), *(const SdsBitmapChunkCandidate **)(header + 92));
    bv_set(*(SdsBitmapChunkCandidate **)(preheader + 92), *(_DWORD *)(header + 60), 0);
    *(_DWORD *)(preheader + 76) = *(_DWORD *)(header + 76);
    *(_DWORD *)(preheader + 80) = header;
    *(_DWORD *)(preheader + 84) = *(_DWORD *)(header + 84);
    *(_DWORD *)(header + 76) = preheader;
    *(_DWORD *)(header + 84) = 0;
    tree_parent = *(_DWORD *)(preheader + 76);
    if ( tree_parent )
    {
      parent_view = *(_DWORD *)(preheader + 76);
      tree_child = *(SdsSourceFlowBlockCandidate **)(tree_parent + 80);
    }
    else
    {
      tree_child = dominator_root_head;
      parent_view = 0;
    }
    if ( (SdsSourceFlowBlockCandidate *)header == tree_child )
    {
      if ( parent_view )
        /* The parent's first dominator child is the header being replaced. */
        *(_DWORD *)(parent_view + 0x50) = preheader;
      else
        dominator_root_head = (SdsSourceFlowBlockCandidate *)preheader;
    }
    else
    {
      while ( tree_child && header != *dominator_next_sibling_slot(tree_child) )
        tree_child = *(SdsSourceFlowBlockCandidate **)dominator_next_sibling_slot(tree_child);
      if ( !tree_child )
        ccm_template_error(str_add_preheader);
      *dominator_next_sibling_slot(tree_child) = preheader;
    }
    *(_DWORD *)(preheader + 88) = *(_DWORD *)(header + 88) - 1;
    mark_tree_bit(preheader, *(_DWORD *)(preheader + 60));
    *(_DWORD *)(preheader + 100) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(preheader + 108) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(preheader + 112) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(preheader + 104) = bv_new(definition_set_bits, 0);
    record_in = *(SdsBitmapChunkCandidate **)(preheader + 100);
    for ( in_chunk = *(int ***)(preheader + 96); in_chunk; in_chunk = (int **)*in_chunk )
    {
      for ( in_index = 0; *((unsigned __int16 *)in_chunk + 2) > in_index; ++in_index )
        bv_or(record_in, (const SdsBitmapChunkCandidate *)in_chunk[in_index + 2][26]);
    }
    bv_cpy(*(SdsBitmapChunkCandidate **)(preheader + 104), record_in);
    first_item = *(_DWORD *)(preheader + 24);
    *(_DWORD *)(first_item + 32) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(first_item + 40) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(first_item + 44) = bv_new(definition_set_bits, 0);
    *(_DWORD *)(first_item + 36) = bv_new(definition_set_bits, 0);
    bv_cpy(*(SdsBitmapChunkCandidate **)(first_item + 32), record_in);
    bv_cpy(*(SdsBitmapChunkCandidate **)(first_item + 36), record_in);
    *(_DWORD *)(preheader + 116) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(preheader + 124) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(preheader + 128) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(preheader + 120) = bv_new(membership_set_bits, 0);
    variable_in = *(SdsBitmapChunkCandidate **)(preheader + 116);
    bv_cpy(variable_in, *(const SdsBitmapChunkCandidate **)(header + 116));
    bv_cpy(*(SdsBitmapChunkCandidate **)(preheader + 120), variable_in);
    first_item_view = *(_DWORD *)(preheader + 24);
    *(_DWORD *)(first_item_view + 48) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(first_item_view + 56) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(first_item_view + 60) = bv_new(membership_set_bits, 0);
    *(_DWORD *)(first_item_view + 52) = bv_new(membership_set_bits, 0);
    bv_cpy(*(SdsBitmapChunkCandidate **)(first_item_view + 48), variable_in);
    bv_cpy(*(SdsBitmapChunkCandidate **)(first_item_view + 52), variable_in);
    outer_loop = *loop_record;
    *(_DWORD *)(preheader + 136) = *loop_record;
    if ( outer_loop )
      *(_DWORD *)(preheader + 140) = *(_DWORD *)(outer_loop + 20);
    while ( outer_loop )
    {
      outer_header = *(_DWORD *)(outer_loop + 12);
      if ( header == outer_header )
      {
        add_member(outer_loop, outer_header, *(_BYTE *)(outer_loop + 24));
        *(_DWORD *)(outer_loop + 12) = preheader;
        *(_BYTE *)(outer_loop + 24) = 0;
      }
      else
      {
        add_member(outer_loop, preheader, 0);
      }
      outer_loop = *(_DWORD *)outer_loop;
    }
    return preheader;
  }
}
