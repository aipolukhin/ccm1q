#include "compiler_abi.h"
#include "options_file.h"
#include "fold_analysis.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

int bv_test(unsigned int *, unsigned int);
int item_tree(int);
extern int stack_pointer_register;
SdsSourceRewriteUse *find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
int block_tests_symbol(const SdsSourceFlowBlock *block,
                       const SdsSourceScopeOwner *tested_owner,
                       const SdsSourceStatement *definition,
                       unsigned int caller_comparison_word);
int bv_test_with_word_index(unsigned int *vector, unsigned int bit, int *chunk_word_index);
int actions_between_have_kind2(int, int);
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
int lib_printf(const char *const Format, ...);
extern char str_rejecting_fold_exp_due_to_no_lv_i[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_fold_use_newline[];
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_and(unsigned int *, int *);
extern char str_rejecting_fold_exp_due_to_variab[];
extern char definition_bits_mismatch_message[];
int bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
int chkalias(int, int);
int free_bitmap(SdsBitmapChunk *bitmap);
enum SdsFoldUseKind find_fold_use(SdsSourceStatement *definition_item,
                                   SdsSourceUseRecord *definition_use,
                                   SdsSourceRewriteUse **use_out, int live_test)
{
  char fold_kind_again;
  SdsSourceUseRecord *fold_item_use;
  char again_kind;
  SdsSourceUseRecord *again_use;
  void *own_owner;
  SdsSourceUseRecord *definition_other;
  unsigned int var_index;
  int kept_bit;
  int needed_bit;
  char between_kind;
  SdsSourceUseRecord *between_use;
  SdsSourceStatement *skip_item;
  char fold_kind;
  char skip_kind;
  SdsExpression *item_expression;
  SdsExpression *assigned;
  SdsSourceScopeOwner *owner_identity;
  SdsSourceRewriteUse *fold_use;
  SdsSourceUseRecord *other_use;
  SdsSourceUseRecord *own_use;
  enum SdsFoldUseKind fold_class;
  SdsBitmapChunk *live_needed;
  SdsSourceStatement *between;
  SdsSourceStatement *between_again;
  SdsSourceStatement *fold_item;
  SdsBitmapChunk *live_kept;
  unsigned int membership;

  *use_out = 0;
  owner_identity = definition_use->owner_identity;
  membership = owner_identity->membership_index;
  if ( !definition_item->live_in || membership == (unsigned int)-1 || bv_test((unsigned int *)definition_item->live_in, membership) )
    return SDS_FOLD_USE_REJECTED;
  item_expression = (SdsExpression *)item_tree((int)definition_item);
  if ( item_expression )
  {
    if ( item_expression->opcode == EXPR_ASSIGN )
    {
      assigned = (SdsExpression *)item_expression->high_word_or_right;
      if ( assigned->opcode == EXPR_REGISTER && assigned->value_or_left == (unsigned int)stack_pointer_register )
        return SDS_FOLD_USE_REJECTED;
    }
  }
  for ( fold_item = definition_item->next; fold_item; fold_item = fold_item->next )
  {
    fold_kind = ((const SdsAction *)fold_item->action_or_context)->kind;
    if ( fold_kind != SDS_ACTION_COLLAPSED_INCREMENT && fold_kind != SDS_ACTION_ELIDED_EXPRESSION )
    {
      fold_use = find_rewrite_use(fold_item, owner_identity, 0);
      if ( fold_use )
      {
        if ( fold_use->definition_count )
          return SDS_FOLD_USE_REJECTED;
        if ( fold_use->use_count == 1 )
        {
          int caller_comparison_word = (int)fold_use;
          if ( fold_item->live_out && !bv_test_with_word_index((unsigned int *)fold_item->live_out, membership, &caller_comparison_word) )
          {
            fold_class = SDS_FOLD_ONE_USE;
          }
          else
          {
            if ( fold_kind != SDS_ACTION_BLOCK_TAIL || !block_tests_symbol(fold_item->owner_block, owner_identity,
                                                         definition_item, caller_comparison_word) )
              return SDS_FOLD_USE_REJECTED;
            for ( skip_item = definition_item->next; skip_item != fold_item; skip_item = skip_item->next )
            {
              skip_kind = ((const SdsAction *)skip_item->action_or_context)->kind;
              if ( skip_kind != SDS_ACTION_COLLAPSED_INCREMENT && skip_kind != SDS_ACTION_ELIDED_EXPRESSION )
                break;
            }
            if ( skip_item != fold_item )
              return SDS_FOLD_USE_REJECTED;
            fold_class = SDS_FOLD_BRANCH_USE;
          }
          *use_out = fold_use;
          break;
        }
        if ( fold_use->use_count )
          return SDS_FOLD_USE_REJECTED;
      }
      if ( *use_out )
        break;
    }
  }
  if ( !*use_out )
    return SDS_FOLD_USE_REJECTED;
  if ( actions_between_have_kind2((int)definition_item, (int)fold_item) )
    return SDS_FOLD_USE_REJECTED;
  live_needed = 0;
  live_kept = 0;
  if ( live_test && definition_item->live_out )
  {
    live_needed = bv_new(membership_set_bits, 0);
    live_kept = bv_new(membership_set_bits, 0);
    for ( other_use = definition_item->first_use; other_use; other_use = other_use->next )
    {
      if ( other_use != definition_use && !other_use->alias_class && ((const SdsSourceScopeOwner *)other_use->owner_identity)->membership_index != (unsigned int)-1 )
        bv_set(live_needed, ((const SdsSourceScopeOwner *)other_use->owner_identity)->membership_index, 1);
    }
  }
  else if ( live_test )
  {
    return SDS_FOLD_USE_REJECTED;
  }
  between = definition_item;
  while ( between != fold_item )
  {
    between = between->next;
    between_kind = ((const SdsAction *)between->action_or_context)->kind;
    if ( between_kind != SDS_ACTION_COLLAPSED_INCREMENT && between_kind != SDS_ACTION_ELIDED_EXPRESSION )
    {
      if ( live_test && compiler_options.dump_function_passes )
      {
        if ( !between->live_in )
        {
          lib_printf(str_rejecting_fold_exp_due_to_no_lv_i);
          print_hex_word(&debug_output_file, (int)between);
          lib_printf(str_fold_use_newline);
          return SDS_FOLD_USE_REJECTED;
        }
        bv_cpy(live_kept, live_needed);
        bv_and((unsigned int *)live_kept, (int *)between->live_in);
        if ( bv_cmp(live_kept, live_needed) )
        {
          lib_printf(str_rejecting_fold_exp_due_to_variab);
          for ( var_index = 0; var_index < membership_set_bits; ++var_index )
          {
            needed_bit = bv_test((unsigned int *)live_needed, var_index);
            kept_bit = bv_test((unsigned int *)live_kept, var_index);
            if ( kept_bit != needed_bit )
              lib_printf(definition_bits_mismatch_message, var_index, needed_bit, kept_bit);
          }
          return SDS_FOLD_USE_REJECTED;
        }
      }
      else if ( live_test )
      {
        if ( !between->live_in )
          return SDS_FOLD_USE_REJECTED;
        bv_cpy(live_kept, live_needed);
        bv_and((unsigned int *)live_kept, (int *)between->live_in);
        if ( bv_cmp(live_kept, live_needed) )
          return SDS_FOLD_USE_REJECTED;
      }
      for ( between_use = between->first_use; between_use; between_use = between_use->next )
      {
        if ( (between_use->alias_class || between_use->definition_count) && (!between_use->alias_class || between_use->implicit_alias_definition_count + (signed char)between_use->alias_definition_count) )
        {
          for ( definition_other = definition_item->first_use; definition_other; definition_other = definition_other->next )
          {
            if ( definition_other != definition_use )
            {
              if ( definition_other->alias_class )
              {
                if ( between_use->alias_class && chkalias(between_use->alias_class, definition_other->alias_class) )
                  return SDS_FOLD_USE_REJECTED;
              }
              else if ( !between_use->alias_class && definition_other->owner_identity == between_use->owner_identity )
              {
                return SDS_FOLD_USE_REJECTED;
              }
            }
          }
        }
      }
    }
  }
  if ( live_needed )
    free_bitmap(live_needed);
  for ( own_use = definition_item->first_use; own_use; own_use = own_use->next )
  {
    if ( own_use != definition_use && !own_use->alias_class && own_use->definition_count && own_use->use_count )
    {
      own_owner = own_use->owner_identity;
      between_again = definition_item;
      while ( between_again != fold_item )
      {
        between_again = between_again->next;
        again_kind = ((const SdsAction *)between_again->action_or_context)->kind;
        if ( again_kind != SDS_ACTION_COLLAPSED_INCREMENT && again_kind != SDS_ACTION_ELIDED_EXPRESSION )
        {
          for ( again_use = between_again->first_use; again_use; again_use = again_use->next )
          {
            if ( !again_use->alias_class && again_use->owner_identity == own_owner )
              return SDS_FOLD_USE_REJECTED;
          }
        }
      }
      fold_kind_again = ((const SdsAction *)fold_item->action_or_context)->kind;
      if ( fold_kind_again != SDS_ACTION_COLLAPSED_INCREMENT && fold_kind_again != SDS_ACTION_ELIDED_EXPRESSION )
      {
        for ( fold_item_use = fold_item->first_use; fold_item_use; fold_item_use = fold_item_use->next )
        {
          if ( !fold_item_use->alias_class && fold_item_use->owner_identity == own_owner )
            return SDS_FOLD_USE_REJECTED;
        }
      }
    }
  }
  return fold_class;
}
