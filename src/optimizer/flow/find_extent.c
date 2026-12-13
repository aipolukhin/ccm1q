#include "compiler_abi.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"
#include "tail_merging.h"

int ccm_template_error(char *Source);
extern char str_find_extent_bn1_exit[];
extern char str_find_extent_bn2_exit[];
int ccm_same_expression(int, int);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern int tail_match_svstk;
void find_extent(SdsTailMatch *extent_out, SdsSourceFlowBlock *first_block, SdsSourceFlowBlock *second_block)
{
  char second_kind;
  char first_kind;
  SdsExpression *second_assign;
  SdsAction *second_expression;
  SdsExpression *first_assign;
  SdsAction *first_expression;
  SdsExpression *first_variable;
  SdsExpression *second_variable;
  SdsExpression *second_indirection;
  SdsExpression *first_indirection;
  SdsExpression *second;
  SdsExpression *first;
  SdsTailMatch saved_extent;
  char second_exit_kind;
  char first_exit_kind;
  char pending_save_region;
  SdsTailMatch extent = {0};
  SdsAction *second_action;
  SdsAction *first_action;

  pending_save_region = 0;
  first_exit_kind = first_block->branch_kind;
  second_exit_kind = second_block->branch_kind;
  switch ( first_exit_kind )
  {
    case SDS_BRANCH_NONE:
    case SDS_BRANCH_CONDITIONAL:
    case SDS_BRANCH_SWITCH:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      goto return_extent;
    case SDS_BRANCH_FALL_THROUGH:
    case SDS_BRANCH_JUMP:
      goto compare_second_exit_kind;
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
      if ( second_exit_kind == first_exit_kind )
        goto compare_second_exit_kind;
      goto return_extent;
    default:
      ccm_template_error(str_find_extent_bn1_exit);
compare_second_exit_kind:
      switch ( second_exit_kind )
      {
        case SDS_BRANCH_NONE:
        case SDS_BRANCH_CONDITIONAL:
        case SDS_BRANCH_SWITCH:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          goto return_extent;
        case SDS_BRANCH_FALL_THROUGH:
        case SDS_BRANCH_JUMP:
          break;
        case SDS_BRANCH_RETURN_VALUE:
        case SDS_BRANCH_RETURN_MEMORY:
          if ( second_exit_kind != first_exit_kind )
            goto return_extent;
          break;
        default:
          ccm_template_error(str_find_extent_bn2_exit);
          break;
      }
      extent.first.block = first_block;
      extent.first.block_number = first_block->block_number;
      extent.second.block = second_block;
      extent.second.block_number = second_block->block_number;
      first_action = first_block->last_action;
      second_action = second_block->last_action;
      if ( first_exit_kind != SDS_BRANCH_RETURN_VALUE )
      {
        if ( first_exit_kind != SDS_BRANCH_RETURN_MEMORY )
          goto scan_remaining_extent_actions;
        goto merge_first_extent_action;
      }
      first = first_block->branch_expression;
      second = second_block->branch_expression;
      if ( ccm_same_expression((int)first, (int)second) )
      {
merge_first_extent_action:
        extent.action_count = 1;
        first_action = an_merge(first_action);
        extent.first.split_action = first_action;
        second_action = an_merge(second_action);
        extent.second.split_action = second_action;
        goto scan_remaining_extent_actions;
      }
      if ( first->opcode != EXPR_ADDRESS_OF )
        goto return_extent;
      if ( second->opcode != EXPR_ADDRESS_OF )
        goto return_extent;
      if ( !same_type_class(&first->type_header, &second->type_header) )
        goto return_extent;
      first_indirection = (SdsExpression *)first->value_or_left;
      second_indirection = (SdsExpression *)second->value_or_left;
      if ( first_indirection->opcode != EXPR_INDIRECTION
        || second_indirection->opcode != EXPR_INDIRECTION
        || !same_type_class(&first_indirection->type_header, &second_indirection->type_header)
        || (first_variable = (SdsExpression *)first_indirection->value_or_left,
            second_variable = (SdsExpression *)second_indirection->value_or_left,
            first_variable->opcode != EXPR_VARIABLE)
        || second_variable->opcode != EXPR_VARIABLE
        || !same_type_class(&first_variable->type_header, &second_variable->type_header)
        || (((const SdsSymbol *)first_variable->value_or_left)->flags & ((const SdsSymbol *)second_variable->value_or_left)->flags & SDS_SYMBOL_TEMPORARY) == 0
        || (first_expression = an_exp(first_action), second_expression = an_exp(second_action), !first_expression)
        || !second_expression
        || (first_assign = first_expression->expression, second_assign = second_expression->expression, first_assign->opcode != EXPR_ASSIGN)
        || second_assign->opcode != EXPR_ASSIGN
        || !ccm_same_expression(first_assign->value_or_left, (int)first_indirection)
        || !ccm_same_expression(second_assign->value_or_left, (int)second_indirection)
        || !ccm_same_expression(first_assign->high_word_or_right, second_assign->high_word_or_right) )
      {
return_extent:
        *extent_out = extent;
        return;
      }
      extent.action_count = 2;
      first_action = an_merge(first_expression);
      extent.first.split_action = first_action;
      second_action = an_merge(second_expression);
      extent.second.split_action = second_action;
scan_remaining_extent_actions:
      first_action = an_exp(first_action);
      second_action = an_exp(second_action);
      while ( first_action && second_action )
      {
        first_kind = first_action->kind;
        second_kind = second_action->kind;
        if ( first_kind == SDS_ACTION_RESTORE_CODEGEN_CONTEXT || first_kind == SDS_ACTION_SAVE_CODEGEN_CONTEXT || second_kind == SDS_ACTION_RESTORE_CODEGEN_CONTEXT || second_kind == SDS_ACTION_SAVE_CODEGEN_CONTEXT )
        {
          if ( second_kind == first_kind )
          {
            if ( first_kind == SDS_ACTION_RESTORE_CODEGEN_CONTEXT )
            {
              if ( pending_save_region )
              {
                first_action = 0;
              }
              else
              {
                saved_extent = extent;
                pending_save_region = 1;
                tail_match_svstk = 1;
                ++extent.action_count;
                extent.first.split_action = an_merge(first_action);
                extent.second.split_action = an_merge(second_action);
                first_action = an_exp(extent.first.split_action);
                second_action = an_exp(extent.second.split_action);
              }
            }
            else if ( first_kind == SDS_ACTION_SAVE_CODEGEN_CONTEXT )
            {
              if ( pending_save_region )
              {
                pending_save_region = 0;
                ++extent.action_count;
                extent.first.split_action = an_merge(first_action);
                extent.second.split_action = an_merge(second_action);
                first_action = an_exp(extent.first.split_action);
                second_action = an_exp(extent.second.split_action);
              }
              else
              {
                first_action = 0;
              }
            }
          }
          else
          {
            first_action = 0;
          }
        }
        else if ( ccm_same_expression(first_action->payload, second_action->payload) )
        {
          ++extent.action_count;
          extent.first.split_action = an_merge(first_action);
          extent.second.split_action = an_merge(second_action);
          first_action = an_exp(extent.first.split_action);
          second_action = an_exp(extent.second.split_action);
        }
        else
        {
          first_action = 0;
        }
      }
      if ( pending_save_region )
        *extent_out = saved_extent;
      else
        *extent_out = extent;
      return;
  }
}
