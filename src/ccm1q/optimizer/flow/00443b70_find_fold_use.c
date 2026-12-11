/* 00443b70 find_fold_use (READ: the later item using the definition's variable in a block, 1 (fold_exp) or 4 (fold_last at the block end), with the aliasing and liveness tests) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int stack_pointer_register __asm__("DAT_004bc73c");
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word) __asm__("FUN_00444608");
extern BOOL __cdecl bv_test_with_word_index(_DWORD *vector, unsigned int bit, int *chunk_word_index);
extern int __cdecl actions_between_have_kind2(int, int) __asm__("FUN_004443a5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_rejecting_fold_exp_due_to_no_lv_i[] __asm__("s_Rejecting_fold_exp_due_to_no_LV_i_004a69fc");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_fold_use_newline[] __asm__("DAT_004a6a30");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_and(_DWORD *, int *) __asm__("FUN_00410eb7");
extern char str_rejecting_fold_exp_due_to_variab[] __asm__("s_Rejecting_fold_exp_due_to_variab_004a6a34");
extern char str_mismatch_at_var_index_v1_v[] __asm__("s_mismatch_at_var_index_%d:_v1=%d_v_004a6a68");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
int __cdecl find_fold_use(_DWORD *definition_item, int *definition_use, SdsSourceRewriteUseCandidate **use_out, int live_test) __asm__("FUN_00443b70");

int __cdecl find_fold_use(_DWORD *definition_item, int *definition_use, SdsSourceRewriteUseCandidate **use_out, int live_test)
{
  char fold_kind_again; // [esp+1Ch] [ebp-74h]
  _DWORD *fold_item_use; // [esp+20h] [ebp-70h]
  char again_kind; // [esp+28h] [ebp-68h]
  _DWORD *again_use; // [esp+2Ch] [ebp-64h]
  int own_owner; // [esp+30h] [ebp-60h]
  int *definition_other; // [esp+40h] [ebp-50h]
  unsigned int var_index; // [esp+48h] [ebp-48h]
  int kept_bit; // [esp+4Ch] [ebp-44h]
  int needed_bit; // [esp+50h] [ebp-40h]
  char between_kind; // [esp+54h] [ebp-3Ch]
  int *between_use; // [esp+58h] [ebp-38h]
  _DWORD *skip_item; // [esp+60h] [ebp-30h]
  char fold_kind; // [esp+68h] [ebp-28h]
  char skip_kind; // [esp+68h] [ebp-28h]
  int item_expression; // [esp+6Ch] [ebp-24h]
  int assigned; // [esp+6Ch] [ebp-24h]
  _DWORD *owner_identity; // [esp+70h] [ebp-20h]
  SdsSourceRewriteUseCandidate *fold_use; // [esp+74h] [ebp-1Ch]
  int *other_use; // [esp+74h] [ebp-1Ch]
  int own_use; // [esp+74h] [ebp-1Ch]
  int fold_class; // [esp+78h] [ebp-18h]
  SdsBitmapChunkCandidate *live_needed; // [esp+7Ch] [ebp-14h]
  _DWORD *between; // [esp+80h] [ebp-10h]
  _DWORD *between_again; // [esp+80h] [ebp-10h]
  _DWORD *fold_item; // [esp+84h] [ebp-Ch]
  SdsBitmapChunkCandidate *live_kept; // [esp+88h] [ebp-8h]
  unsigned int membership; // [esp+8Ch] [ebp-4h]

  *use_out = nullptr;
  owner_identity = (_DWORD *)definition_use[4];
  membership = owner_identity[8];
  if ( !definition_item[12] || membership == -1 || bv_test((_DWORD *)definition_item[12], membership) )
    return 0;
  item_expression = item_tree((int)definition_item);
  if ( item_expression )
  {
    if ( *(_BYTE *)(item_expression + 10) == 51 )
    {
      assigned = *(_DWORD *)(item_expression + 32);
      if ( *(_BYTE *)(assigned + 10) == 10 && *(_DWORD *)(assigned + 28) == stack_pointer_register )
        return 0;
    }
  }
  for ( fold_item = (_DWORD *)definition_item[1]; fold_item; fold_item = (_DWORD *)fold_item[1] )
  {
    fold_kind = *(_BYTE *)(fold_item[4] + 21);
    if ( fold_kind != 28 && fold_kind != 29 )
    {
      fold_use = find_rewrite_use(fold_item, owner_identity, 0);
      if ( fold_use )
      {
        if ( fold_use->routing_flag_21 )
          return 0;
        if ( fold_use->routing_flag_20 == 1 )
        {
          /* The frame slot at 00443d28 overlaps the rewrite lookup's result
           * at 00461831 or the word index stored by bv_test at 00410d0c. */
          int caller_comparison_word = (int)fold_use;
          if ( fold_item[13] && !bv_test_with_word_index((_DWORD *)fold_item[13], membership, &caller_comparison_word) )
          {
            fold_class = 1;
          }
          else
          {
            if ( fold_kind != 23 || !block_tests_symbol(fold_item[3], (int)owner_identity,
                                                       (int)definition_item, caller_comparison_word) )
              return 0;
            for ( skip_item = (_DWORD *)definition_item[1]; skip_item != fold_item; skip_item = (_DWORD *)skip_item[1] )
            {
              skip_kind = *(_BYTE *)(skip_item[4] + 21);
              if ( skip_kind != 28 && skip_kind != 29 )
                break;
            }
            if ( skip_item != fold_item )
              return 0;
            fold_class = 4;
          }
          *use_out = fold_use;
          break;
        }
        if ( fold_use->routing_flag_20 )
          return 0;
      }
      if ( *use_out )
        break;
    }
  }
  if ( !*use_out )
    return 0;
  if ( actions_between_have_kind2((int)definition_item, (int)fold_item) )
    return 0;
  live_needed = nullptr;
  live_kept = nullptr;
  if ( live_test && definition_item[13] )
  {
    live_needed = bv_new(membership_set_bits, 0);
    live_kept = bv_new(membership_set_bits, 0);
    for ( other_use = (int *)definition_item[7]; other_use; other_use = (int *)*other_use )
    {
      if ( other_use != definition_use && !other_use[3] && *(_DWORD *)(other_use[4] + 32) != -1 )
        bv_set(live_needed, *(_DWORD *)(other_use[4] + 32), 1);
    }
  }
  else if ( live_test )
  {
    return 0;
  }
  between = definition_item;
  while ( between != fold_item )
  {
    between = (_DWORD *)between[1];
    between_kind = *(_BYTE *)(between[4] + 21);
    if ( between_kind != 28 && between_kind != 29 )
    {
      if ( live_test && opt_5b_function_dump )
      {
        if ( !between[12] )
        {
          lib_printf(str_rejecting_fold_exp_due_to_no_lv_i);
          print_hex_word(&debug_output_file, (int)between);
          lib_printf(str_fold_use_newline);
          return 0;
        }
        bv_cpy(live_kept, live_needed);
        bv_and(live_kept, (int *)between[12]);
        if ( bv_cmp(live_kept, live_needed) )
        {
          lib_printf(str_rejecting_fold_exp_due_to_variab);
          for ( var_index = 0; var_index < membership_set_bits; ++var_index )
          {
            needed_bit = bv_test(live_needed, var_index);
            kept_bit = bv_test(live_kept, var_index);
            if ( kept_bit != needed_bit )
              lib_printf(str_mismatch_at_var_index_v1_v, var_index, needed_bit, kept_bit);
          }
          return 0;
        }
      }
      else if ( live_test )
      {
        if ( !between[12] )
          return 0;
        bv_cpy(live_kept, live_needed);
        bv_and(live_kept, (int *)between[12]);
        if ( bv_cmp(live_kept, live_needed) )
          return 0;
      }
      for ( between_use = (int *)between[7]; between_use; between_use = (int *)*between_use )
      {
        if ( (between_use[3] || *((_BYTE *)between_use + 33)) && (!between_use[3] || *((char *)between_use + 39) + *((char *)between_use + 38)) )
        {
          for ( definition_other = (int *)definition_item[7]; definition_other; definition_other = (int *)*definition_other )
          {
            if ( definition_other != definition_use )
            {
              if ( definition_other[3] )
              {
                if ( between_use[3] && chkalias(between_use[3], definition_other[3]) )
                  return 0;
              }
              else if ( !between_use[3] && definition_other[4] == between_use[4] )
              {
                return 0;
              }
            }
          }
        }
      }
    }
  }
  if ( live_needed )
    free_bitmap(live_needed);
  for ( own_use = definition_item[7]; own_use; own_use = *(_DWORD *)own_use )
  {
    if ( (int *)own_use != definition_use && !*(_DWORD *)(own_use + 12) && *(_BYTE *)(own_use + 33) && *(_BYTE *)(own_use + 32) )
    {
      own_owner = *(_DWORD *)(own_use + 16);
      between_again = definition_item;
      while ( between_again != fold_item )
      {
        between_again = (_DWORD *)between_again[1];
        again_kind = *(_BYTE *)(between_again[4] + 21);
        if ( again_kind != 28 && again_kind != 29 )
        {
          for ( again_use = (_DWORD *)between_again[7]; again_use; again_use = (_DWORD *)*again_use )
          {
            if ( !again_use[3] && again_use[4] == own_owner )
              return 0;
          }
        }
      }
      fold_kind_again = *(_BYTE *)(fold_item[4] + 21);
      if ( fold_kind_again != 28 && fold_kind_again != 29 )
      {
        for ( fold_item_use = (_DWORD *)fold_item[7]; fold_item_use; fold_item_use = (_DWORD *)*fold_item_use )
        {
          if ( !fold_item_use[3] && fold_item_use[4] == own_owner )
            return 0;
        }
      }
    }
  }
  return fold_class;
}
