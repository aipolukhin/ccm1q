/* 0045f69b move_invar_temp (BINARY_PREFIX: strings move_invar_temp - ...) */
/* IDA 0045f69b. The temporary assignment action copies +0x08 from the original item context before rewiring the
 * invariant. */
#include "ccm1q_raw.h"
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char temporaries_closed __asm__("DAT_004bd6c0");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_move_invar_temp[] __asm__("s_move_invar_temp_004a84b0");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern SdsCompilerActionCandidate *__cdecl bb_iexp_an(int, int, int) __asm__("FUN_00407b38");
extern _DWORD *__cdecl rebuild_items(_DWORD *) __asm__("FUN_0040b07e");
extern int __cdecl refind_item_objects(void *, SdsNodeCandidate *) __asm__("FUN_00461d9d");
extern char str_move_invar_temp_bad_def_chunk[] __asm__("s_move_invar_temp_bad_def_chunk_004a84c0");
extern char str_move_invar_temp_bad_vndx[] __asm__("s_move_invar_temp_bad_vndx_004a84e0");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern char str_move_invar_temp_no_def[] __asm__("s_move_invar_temp_-_no_def_004a84fc");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern int __cdecl lv_repair_block(int a1) __asm__("FUN_00456e6c");
extern int __cdecl rd_repair_block(int) __asm__("FUN_0046d3fd");
extern int __cdecl move_invariant(_DWORD *a1, _DWORD *a2) __asm__("FUN_0045f3e0");
int __cdecl move_invar_temp(_DWORD *preheader, _DWORD *invariant_item) __asm__("FUN_0045f69b");

int __cdecl move_invar_temp(_DWORD *preheader, _DWORD *invariant_item)
{
  SdsNodeCandidate *temporary_lvalue; // eax
  SdsCompilerActionCandidate *assignment_action; // eax
  SdsBitmapChunkCandidate *reaching_definitions_in; // eax
  SdsBitmapChunkCandidate *reaching_definitions_out; // eax
  SdsBitmapChunkCandidate *live_variables_in; // eax
  SdsBitmapChunkCandidate *live_variables_out; // eax
  SdsBitmapChunkCandidate *generated_definitions; // eax
  SdsBitmapChunkCandidate *killed_definitions; // eax
  SdsBitmapChunkCandidate *local_uses; // eax
  SdsBitmapChunkCandidate *local_definitions; // eax
  unsigned int value_hi_or_right_20; // [esp-8h] [ebp-60h]
  int *related; // [esp+Ch] [ebp-4Ch]
  SdsBitmapChunkCandidate *related_mask; // [esp+10h] [ebp-48h]
  int owner_view; // [esp+14h] [ebp-44h]
  int use_owner; // [esp+18h] [ebp-40h]
  _DWORD *index_chunk; // [esp+20h] [ebp-38h]
  _DWORD *new_use; // [esp+24h] [ebp-34h]
  SdsNodeCandidate *temporary; // [esp+28h] [ebp-30h]
  _DWORD *temp_item; // [esp+2Ch] [ebp-2Ch]
  SdsNodeCandidate *item_expression; // [esp+30h] [ebp-28h]
  SdsTypeHeaderCandidate item_type; // [esp+38h] [ebp-20h] BYREF
  unsigned int bit_index; // [esp+40h] [ebp-18h]
  _DWORD *item_view; // [esp+44h] [ebp-14h]
  SdsNodeCandidate *new_assign; // [esp+48h] [ebp-10h]
  unsigned int record_index; // [esp+4Ch] [ebp-Ch]
  _DWORD *use_view; // [esp+50h] [ebp-8h]
  char closed_before; // [esp+54h] [ebp-4h]

  item_expression = (SdsNodeCandidate *)item_tree((int)invariant_item);
  copy_words8(&item_type, item_expression);
  closed_before = temporaries_closed;
  temporaries_closed = 0;
  temporary = make_temporary(&item_type);
  temporaries_closed = closed_before;
  if ( item_expression->opcode != 51 )
    ccm_template_error(str_move_invar_temp);
  value_hi_or_right_20 = item_expression->value_hi_or_right_20;
  temporary_lvalue = copy_expression_tree(temporary);
  new_assign = make_node(0x33u, (unsigned int)temporary_lvalue, value_hi_or_right_20, &item_type);
  item_expression->value_hi_or_right_20 = (unsigned int)temporary;
  clear_tree_flag_80((int)new_assign);
  assignment_action = bb_iexp_an(invariant_item[3], invariant_item[4], (int)new_assign);
  assignment_action->unknown_08 = *(_DWORD *)(invariant_item[4] + 8);
  temp_item = (_DWORD *)assignment_action->polymorphic_0c;
  *temp_item = *invariant_item;
  rebuild_items((_DWORD *)invariant_item[3]);
  refind_item_objects(temp_item, new_assign);
  refind_item_objects(invariant_item, item_expression);
  for ( new_use = (_DWORD *)temp_item[7]; new_use; new_use = (_DWORD *)*use_view )
  {
    use_view = new_use;
    if ( !new_use[3] && use_view[4] && use_view[7] )
    {
      index_chunk = (_DWORD *)use_view[7];
      if ( *index_chunk || index_chunk[1] != 1 )
        ccm_template_error(str_move_invar_temp_bad_def_chunk);
      record_index = index_chunk[2];
      bit_index = *(_DWORD *)(use_view[4] + 32);
      if ( bit_index == -1 )
        ccm_template_error(str_move_invar_temp_bad_vndx);
      use_owner = use_view[4];
      owner_view = use_owner;
      if ( *(_DWORD *)(use_owner + 80) && !*(_DWORD *)(use_owner + 84) )
      {
        owner_view = use_view[4];
        *(_DWORD *)(use_owner + 84) = bv_new(definition_set_bits, 0);
      }
      related_mask = *(SdsBitmapChunkCandidate **)(owner_view + 84);
      for ( related = *(int **)(owner_view + 80); related; related = (int *)*related )
      {
        if ( !*((_BYTE *)related + 20) )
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
  bv_cpy((SdsBitmapChunkCandidate *)item_view[14], (const SdsBitmapChunkCandidate *)invariant_item[14]);
  bv_clear((SdsBitmapChunkCandidate *)invariant_item[14]);
  bv_set((SdsBitmapChunkCandidate *)invariant_item[14], bit_index, 1);
  bv_set((SdsBitmapChunkCandidate *)temp_item[15], bit_index, 1);
  bv_set((SdsBitmapChunkCandidate *)temp_item[10], record_index, 1);
  lv_repair_block(invariant_item[3]);
  rd_repair_block(invariant_item[3]);
  return move_invariant(preheader, temp_item);
}
