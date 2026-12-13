#include "compiler_abi.h"
#include "statement_allocation.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"

int bbc_hascode(int);
unsigned int lv_repair_block(int *);
unsigned int sole_definition_reference(unsigned int *);
unsigned int item_tree(int);
unsigned int fold_constants(unsigned int *, int, int, unsigned int *);
unsigned int fold_exp(int *, unsigned int *, int);
unsigned int fold_last(int *, unsigned int *, int);
unsigned int refresh_moved_objects(int *, unsigned int *, int);
unsigned int foldable_constant_definition(unsigned int *, int);
unsigned int fold_intermediate(int *, unsigned int *, int, int, unsigned int *);
unsigned int can_fold_complex(int *, unsigned int *, int, int *);
unsigned int fold_complex(int *, unsigned int *, int, int, unsigned int *);
int fold_expressions(int *block_list, int fold_mode, unsigned int *changed_word, int allow_uses)
{
  int definition_tree;
  int constants_folded;
  enum SdsFoldUseKind use_kind;
  char next_kind;
  SdsExpression *fold_target;
  int complex_target;
  SdsSourceStatement *next_item;
  int next_tree;
  SdsSourceUseRecord *use_record;
  int folded_use;
  SdsSourceStatement *use_item;
  SdsExpression *definition_node;
  SdsSourceUseRecord *sole_use;
  SdsSourceStatement *definition_item;
  int block_changed;
  SdsSourceFlowBlock *fold_block;
  int any_changed;

  *changed_word = 0;
  any_changed = 0;
  if ( !compiler_options.optimize_expressions )
    return any_changed;
  fold_block = (SdsSourceFlowBlock *)block_list;
examine_next_block:
  if ( fold_block )
  {
    block_changed = 0;
    for ( definition_item = fold_block->first_statement; ; definition_item = definition_item->next )
    {
      if ( !definition_item )
      {
        if ( block_changed )
        {
          bbc_hascode((int)fold_block);
          lv_repair_block((int *)fold_block);
        }
        any_changed |= block_changed;
        fold_block = fold_block->next;
        goto examine_next_block;
      }
      sole_use = (SdsSourceUseRecord *)sole_definition_reference((unsigned int *)definition_item);
      if ( sole_use )
      {
        if ( foldable_constant_definition((unsigned int *)definition_item, (int)sole_use) )
        {
          definition_tree = item_tree((int)definition_item);
          constants_folded = fold_constants((unsigned int *)definition_item, (int)sole_use, definition_tree, changed_word);
          block_changed |= constants_folded;
        }
        else if ( allow_uses )
        {
          use_kind = find_fold_use(definition_item, sole_use, &use_record, fold_mode);
          if ( use_kind == SDS_FOLD_ONE_USE )
          {
            folded_use = fold_exp((int *)fold_block, (unsigned int *)definition_item, (int)use_record);
          }
          else if ( use_kind == SDS_FOLD_BRANCH_USE )
          {
            folded_use = fold_mode ? fold_last((int *)fold_block, (unsigned int *)definition_item, (int)use_record) : 0;
          }
          else
          {
            folded_use = 0;
          }
          if ( folded_use )
          {
            use_item = use_record->context_handle;
            if ( fold_mode )
              copy_statement_allocation(use_item, definition_item);
            else
              refresh_moved_objects((int *)fold_block, (unsigned int *)definition_item, (int)use_item);
            block_changed |= folded_use;
          }
        }
      }
      else if ( allow_uses )
      {
        definition_node = (SdsExpression *)item_tree((int)definition_item);
        if ( definition_node )
        {
          if ( (backend_opcode_class_flags[definition_node->opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
          {
            for ( next_item = definition_item->next; next_item; next_item = next_item->next )
            {
              next_tree = item_tree((int)next_item);
              if ( next_tree )
                break;
            }
            if ( next_item )
            {
              next_kind = ((const SdsAction *)next_item->action_or_context)->kind;
              if ( next_kind == SDS_ACTION_BLOCK_TAIL && is_fold_inter(fold_block, definition_item, definition_node, &fold_target) )
              {
                fold_intermediate((int *)fold_block, (unsigned int *)definition_item, (int)definition_node, (int)fold_target, changed_word);
                block_changed |= 1u;
                if ( fold_mode )
                  goto copy_assignment_state;
                refresh_moved_objects((int *)fold_block, (unsigned int *)definition_item, (int)fold_block->statement_tail);
              }
              else
              {
                for ( next_item = definition_item->next; fold_mode; next_item = next_item->next )
                {
                  if ( !next_item )
                    break;
                  next_tree = item_tree((int)next_item);
                  if ( next_tree )
                    break;
                }
                if ( next_item )
                  next_kind = ((const SdsAction *)next_item->action_or_context)->kind;
                if ( next_kind == SDS_ACTION_BLOCK_TAIL && can_fold_complex((int *)fold_block, (unsigned int *)definition_item, (int)definition_node, &complex_target) && fold_complex((int *)fold_block, (unsigned int *)definition_item, (int)definition_node, complex_target, changed_word) )
                {
                  block_changed |= 1u;
                  if ( fold_mode )
                  {
copy_assignment_state:
                    copy_statement_allocation(fold_block->statement_tail, definition_item);
                    continue;
                  }
                  refresh_moved_objects((int *)fold_block, (unsigned int *)definition_item, (int)fold_block->statement_tail);
                }
              }
            }
          }
        }
      }
    }
  }
  return any_changed;
}
