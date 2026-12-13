#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern int __cdecl item_tree(int);
extern int stack_pointer_register;
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word);
extern int __cdecl bv_test_with_word_index(unsigned int *vector, unsigned int bit, int *chunk_word_index);
extern int __cdecl actions_between_have_kind2(int, int);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern int lib_printf(const char *const Format, ...);
extern char str_rejecting_fold_exp_due_to_no_lv_i[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_fold_use_newline[];
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_and(unsigned int *, int *);
extern char str_rejecting_fold_exp_due_to_variab[];
extern char str_mismatch_at_var_index_v1_v[];
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int __cdecl chkalias(int, int);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
int __cdecl find_fold_use(unsigned int *definition_item, int *definition_use, SdsSourceRewriteUse **use_out, int live_test);

int __cdecl find_fold_use(unsigned int *definition_item, int *definition_use, SdsSourceRewriteUse **use_out, int live_test)
{
  char fold_kind_again;
  unsigned int *fold_item_use;
  char again_kind;
  unsigned int *again_use;
  int own_owner;
  int *definition_other;
  unsigned int var_index;
  int kept_bit;
  int needed_bit;
  char between_kind;
  int *between_use;
  unsigned int *skip_item;
  char fold_kind;
  char skip_kind;
  int item_expression;
  int assigned;
  unsigned int *owner_identity;
  SdsSourceRewriteUse *fold_use;
  int *other_use;
  int own_use;
  int fold_class;
  SdsBitmapChunk *live_needed;
  unsigned int *between;
  unsigned int *between_again;
  unsigned int *fold_item;
  SdsBitmapChunk *live_kept;
  unsigned int membership;

  *use_out = 0;
  owner_identity = (unsigned int *)definition_use[4];
  membership = owner_identity[8];
  if ( !definition_item[12] || membership == -1 || bv_test((unsigned int *)definition_item[12], membership) )
    return 0;
  item_expression = item_tree((int)definition_item);
  if ( item_expression )
  {
    if ( *(unsigned char *)(item_expression + 10) == 51 )
    {
      assigned = *(unsigned int *)(item_expression + 32);
      if ( *(unsigned char *)(assigned + 10) == 10 && *(unsigned int *)(assigned + 28) == stack_pointer_register )
        return 0;
    }
  }
  for ( fold_item = (unsigned int *)definition_item[1]; fold_item; fold_item = (unsigned int *)fold_item[1] )
  {
    fold_kind = *(unsigned char *)(fold_item[4] + 21);
    if ( fold_kind != 28 && fold_kind != 29 )
    {
      fold_use = find_rewrite_use(fold_item, owner_identity, 0);
      if ( fold_use )
      {
        if ( fold_use->definition_count )
          return 0;
        if ( fold_use->use_count == 1 )
        {
           

          int caller_comparison_word = (int)fold_use;
          if ( fold_item[13] && !bv_test_with_word_index((unsigned int *)fold_item[13], membership, &caller_comparison_word) )
          {
            fold_class = 1;
          }
          else
          {
            if ( fold_kind != 23 || !block_tests_symbol(fold_item[3], (int)owner_identity,
                                                       (int)definition_item, caller_comparison_word) )
              return 0;
            for ( skip_item = (unsigned int *)definition_item[1]; skip_item != fold_item; skip_item = (unsigned int *)skip_item[1] )
            {
              skip_kind = *(unsigned char *)(skip_item[4] + 21);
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
        if ( fold_use->use_count )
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
  live_needed = 0;
  live_kept = 0;
  if ( live_test && definition_item[13] )
  {
    live_needed = bv_new(membership_set_bits, 0);
    live_kept = bv_new(membership_set_bits, 0);
    for ( other_use = (int *)definition_item[7]; other_use; other_use = (int *)*other_use )
    {
      if ( other_use != definition_use && !other_use[3] && *(unsigned int *)(other_use[4] + 32) != -1 )
        bv_set(live_needed, *(unsigned int *)(other_use[4] + 32), 1);
    }
  }
  else if ( live_test )
  {
    return 0;
  }
  between = definition_item;
  while ( between != fold_item )
  {
    between = (unsigned int *)between[1];
    between_kind = *(unsigned char *)(between[4] + 21);
    if ( between_kind != 28 && between_kind != 29 )
    {
      if ( live_test && compiler_options.dump_function_passes )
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
        if ( (between_use[3] || *((unsigned char *)between_use + 33)) && (!between_use[3] || *((char *)between_use + 39) + *((char *)between_use + 38)) )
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
  for ( own_use = definition_item[7]; own_use; own_use = *(unsigned int *)own_use )
  {
    if ( (int *)own_use != definition_use && !*(unsigned int *)(own_use + 12) && *(unsigned char *)(own_use + 33) && *(unsigned char *)(own_use + 32) )
    {
      own_owner = *(unsigned int *)(own_use + 16);
      between_again = definition_item;
      while ( between_again != fold_item )
      {
        between_again = (unsigned int *)between_again[1];
        again_kind = *(unsigned char *)(between_again[4] + 21);
        if ( again_kind != 28 && again_kind != 29 )
        {
          for ( again_use = (unsigned int *)between_again[7]; again_use; again_use = (unsigned int *)*again_use )
          {
            if ( !again_use[3] && again_use[4] == own_owner )
              return 0;
          }
        }
      }
      fold_kind_again = *(unsigned char *)(fold_item[4] + 21);
      if ( fold_kind_again != 28 && fold_kind_again != 29 )
      {
        for ( fold_item_use = (unsigned int *)fold_item[7]; fold_item_use; fold_item_use = (unsigned int *)*fold_item_use )
        {
          if ( !fold_item_use[3] && fold_item_use[4] == own_owner )
            return 0;
        }
      }
    }
  }
  return fold_class;
}
