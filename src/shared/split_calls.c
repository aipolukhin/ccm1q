#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "compiler_operators.h"
#include "expression_splitting.h"
#include "ir_action_codes.h"

extern char str_split_calls_1_bad_action[];
extern char str_split_calls_1[];
extern char str_split_calls_1_bad_action_3[];
extern char str_split_calls_1_3[];
extern char str_split_calls_bad_action[];
extern char str_split_calls[];
int split_calls(SdsSourceFlowBlock *block)
{
  unsigned int expression_calls_split;
  unsigned int exit_calls_split;
  SdsAction *call_action;
  SdsExpression *marked_exit_tree;
  unsigned int marked_exit_split;
  const SdsExpression *resplit_exit;
  SdsExpression *marked_expression_tree;
  unsigned int marked_expression_split;
  const SdsExpression *resplit_expression;
  SdsAction *resplit_action;
  SdsSourceFlowBlock *next_block;
  SdsExpression *exit_tree;
  unsigned int exit_split;
  const SdsExpression *split_exit;
  SdsExpression *expression_tree;
  unsigned int expression_split;
  const SdsExpression *split_expression;
  SdsAction *first_pass_action;
  SdsSourceFlowBlock *first_pass_next_block;
  SdsSourceFlowBlock *first_block;
  int calls_pending;

  first_block = block;
  calls_pending = 0;
  while ( block )
  {
    first_pass_next_block = block->next;
    for ( first_pass_action = block->first_action; first_pass_action; first_pass_action = first_pass_action->next )
    {
      switch ( first_pass_action->kind )
      {
        case SDS_ACTION_EXPRESSION:
          expression_tree = first_pass_action->expression;
          expression_split = 0;
          split_expression = split_conditional_values(&block, first_pass_action, expression_tree, EXPR_VOID, &expression_split);
          *expression_tree = *split_expression;
          break;
        case SDS_ACTION_BIND_TEMPORARY:
        case SDS_ACTION_ASSIGN_PARAMETER:
          report_internal_error(str_split_calls_1_bad_action);
          break;
        case SDS_ACTION_BLOCK_TAIL:
          switch ( block->branch_kind )
          {
            case SDS_BRANCH_NONE:
            case SDS_BRANCH_FALL_THROUGH:
            case SDS_BRANCH_JUMP:
            case SDS_BRANCH_RETURN_MEMORY:
            case SDS_BRANCH_JUMP_WITH_CONDITION:
              continue;
            case SDS_BRANCH_CONDITIONAL:
            case SDS_BRANCH_RETURN_VALUE:
            case SDS_BRANCH_SWITCH:
              exit_tree = block->branch_expression;
              exit_split = 0;
              split_exit = split_conditional_values(&block, first_pass_action, exit_tree, EXPR_VOID, &exit_split);
              *exit_tree = *split_exit;
              break;
            default:
              report_internal_error(str_split_calls_1);
              break;
          }
          break;
        default:
          continue;
      }
    }
    block = first_pass_next_block;
  }
  do
  {
    if ( calls_pending )
    {
      for ( block = first_block; block; block = next_block )
      {
        next_block = block->next;
        for ( resplit_action = block->first_action; resplit_action; resplit_action = resplit_action->next )
        {
          switch ( resplit_action->kind )
          {
            case SDS_ACTION_EXPRESSION:
              if ( (resplit_action->flags & SDS_ACTION_ARGUMENT_SPLIT_PENDING) != 0 )
              {
                marked_expression_tree = resplit_action->expression;
                marked_expression_split = 0;
                resplit_expression = split_conditional_values(&block, resplit_action, marked_expression_tree, EXPR_VOID, &marked_expression_split);
                *marked_expression_tree = *resplit_expression;
                if ( !marked_expression_split )
                  resplit_action->flags &= ~SDS_ACTION_ARGUMENT_SPLIT_PENDING;
              }
              break;
            case SDS_ACTION_BIND_TEMPORARY:
            case SDS_ACTION_ASSIGN_PARAMETER:
              report_internal_error(str_split_calls_1_bad_action_3);
              break;
            case SDS_ACTION_BLOCK_TAIL:
              switch ( block->branch_kind )
              {
                case SDS_BRANCH_NONE:
                case SDS_BRANCH_FALL_THROUGH:
                case SDS_BRANCH_JUMP:
                case SDS_BRANCH_RETURN_MEMORY:
                case SDS_BRANCH_JUMP_WITH_CONDITION:
                  continue;
                case SDS_BRANCH_CONDITIONAL:
                case SDS_BRANCH_RETURN_VALUE:
                case SDS_BRANCH_SWITCH:
                  if ( (resplit_action->flags & SDS_ACTION_ARGUMENT_SPLIT_PENDING) != 0 )
                  {
                    marked_exit_tree = block->branch_expression;
                    marked_exit_split = 0;
                    resplit_exit = split_conditional_values(&block, resplit_action, marked_exit_tree, EXPR_VOID, &marked_exit_split);
                    *marked_exit_tree = *resplit_exit;
                    if ( !marked_exit_split )
                      resplit_action->flags &= ~SDS_ACTION_ARGUMENT_SPLIT_PENDING;
                  }
                  break;
                default:
                  report_internal_error(str_split_calls_1_3);
                  break;
              }
              break;
            default:
              continue;
          }
        }
      }
    }
    calls_pending = 0;
    for ( block = first_block; block; block = next_block )
    {
      next_block = block->next;
      for ( call_action = block->first_action; call_action; call_action = call_action->next )
      {
        switch ( call_action->kind )
        {
          case SDS_ACTION_EXPRESSION:
            if ( (call_action->flags & SDS_ACTION_ARGUMENT_SPLIT_PENDING) != 0 )
            {
              call_action->flags &= ~SDS_ACTION_ARGUMENT_SPLIT_PENDING;
              expression_calls_split = split_calls_in_tree(&block, call_action, call_action->expression);
              calls_pending |= expression_calls_split;
            }
            break;
          case SDS_ACTION_BIND_TEMPORARY:
          case SDS_ACTION_ASSIGN_PARAMETER:
            report_internal_error(str_split_calls_bad_action);
            break;
          case SDS_ACTION_BLOCK_TAIL:
            switch ( block->branch_kind )
            {
              case SDS_BRANCH_NONE:
              case SDS_BRANCH_FALL_THROUGH:
              case SDS_BRANCH_JUMP:
              case SDS_BRANCH_RETURN_MEMORY:
              case SDS_BRANCH_JUMP_WITH_CONDITION:
                continue;
              case SDS_BRANCH_CONDITIONAL:
              case SDS_BRANCH_RETURN_VALUE:
              case SDS_BRANCH_SWITCH:
                if ( (call_action->flags & SDS_ACTION_ARGUMENT_SPLIT_PENDING) != 0 )
                {
                  call_action->flags &= ~SDS_ACTION_ARGUMENT_SPLIT_PENDING;
                  exit_calls_split = split_calls_in_tree(&block, call_action, block->branch_expression);
                  calls_pending |= exit_calls_split;
                }
                break;
              default:
                report_internal_error(str_split_calls);
                break;
            }
            break;
          default:
            continue;
        }
      }
    }
  }
  while ( calls_pending );
  return 1;
}
