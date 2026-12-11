/* 0045f3e0 move_invariant (BINARY_TAG: string move_invariant) */
/* IDA 0045f3e0. The hoisted action inherits word +0x08 from the source item's block. This path copies it
 * without interpreting it. */
#include "ccm1q_raw.h"
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern SdsCompilerActionCandidate *__cdecl bb_iexp_an(int, int, int) __asm__("FUN_00407b38");
extern _DWORD *__cdecl rebuild_items(_DWORD *) __asm__("FUN_0040b07e");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_move_invariant_bad_def_chunk[] __asm__("s_move_invariant_bad_def_chunk_004a8478");
extern char str_move_invariant_bad_def[] __asm__("s_move_invariant_bad_def_004a8498");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern int __cdecl lv_repair_block(int a1) __asm__("FUN_00456e6c");
extern int __cdecl rd_repair_block(int) __asm__("FUN_0046d3fd");
int __cdecl move_invariant(_DWORD *preheader, _DWORD *invariant_item) __asm__("FUN_0045f3e0");

int __cdecl move_invariant(_DWORD *preheader, _DWORD *invariant_item)
{
  SdsCompilerActionCandidate *new_action; // eax
  int *definition; // [esp+14h] [ebp-24h]
  _DWORD *index_chunk; // [esp+18h] [ebp-20h]
  _DWORD *use_record; // [esp+1Ch] [ebp-1Ch]
  _DWORD *moved_item; // [esp+20h] [ebp-18h]
  int item_expression; // [esp+24h] [ebp-14h]

  item_expression = item_tree((int)invariant_item);
  clear_tree_flag_80(item_expression);
  new_action = bb_iexp_an((int)preheader, preheader[5], item_expression);
  new_action->unknown_08 = *(_DWORD *)(invariant_item[4] + 8);
  moved_item = (_DWORD *)new_action->polymorphic_0c;
  *moved_item = *invariant_item;
  rebuild_items(preheader);
  moved_item[7] = invariant_item[7];
  for ( use_record = (_DWORD *)moved_item[7]; use_record; use_record = (_DWORD *)*use_record )
  {
    use_record[1] = moved_item;
    if ( !use_record[3] && use_record[4] && use_record[7] )
    {
      index_chunk = (_DWORD *)use_record[7];
      if ( *index_chunk || index_chunk[1] != 1 )
        ccm_template_error(str_move_invariant_bad_def_chunk);
      for ( definition = *(int **)(use_record[4] + 80); definition && (*((_BYTE *)definition + 20) || definition[1] != index_chunk[2]); definition = (int *)*definition )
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
  *(_BYTE *)(invariant_item[4] + 21) = 29;
  invariant_item[7] = 0;
  lv_repair_block(invariant_item[3]);
  lv_repair_block((int)preheader);
  rd_repair_block(invariant_item[3]);
  return rd_repair_block((int)preheader);
}
