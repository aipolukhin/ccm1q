#include "compiler_abi.h"
#include "statement_allocation.h"
#include "options_file.h"
#include "address_increments.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

SdsPendingAddressIncrement *reset_counter_once(int reset);
SdsExpression *backend_copy_expression_node(const void *);
int lib_printf(const char *const Format, ...);
extern char str_postflag_collapse_action_index[];
int ccm_same_expression(int, int);
extern char str_preflag_ba_last_action_index[];
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
int find_single_occurrence(SdsExpression *node, int);
extern char str_preflag_not_last_action_index[];
int fold_expressions_all(int *, int, unsigned int *);
int postflag_collapse(int *block_list)
{
  int result = compiler_options.optimize_expressions;
  if ( !result )
    return result;

  for ( SdsPendingAddressIncrement *pending = reset_counter_once(0); pending; pending = pending->next )
  {
    if ( !(pending->flags & (SDS_INCREMENT_MATCHED | SDS_INCREMENT_EXPANDED)) )
      continue;
    SdsSourceStatement *use = pending->use_item;
    SdsAction *use_action = use->action_or_context;
    if ( use_action->kind == SDS_ACTION_COLLAPSED_INCREMENT || use_action->kind == SDS_ACTION_ELIDED_EXPRESSION )
      continue;
    int backward = (pending->flags & SDS_INCREMENT_BACKWARD) != 0;
    SdsSourceStatement *neighbor = backward ? use->previous : use->next;
    SdsAction *neighbor_action = 0;
    while ( neighbor )
    {
      neighbor_action = neighbor->action_or_context;
      if ( neighbor_action->kind != SDS_ACTION_COLLAPSED_INCREMENT && neighbor_action->kind != SDS_ACTION_ELIDED_EXPRESSION )
        break;
      neighbor = backward ? neighbor->previous : neighbor->next;
    }
    if ( !neighbor )
      continue;

    if ( backward )
    {
      if ( neighbor_action->kind != SDS_ACTION_EXPRESSION && neighbor_action->kind != SDS_ACTION_BIND_TEMPORARY
        && neighbor_action->kind != SDS_ACTION_ASSIGN_PARAMETER )
        continue;
      const SdsExpression *assignment = neighbor_action->expression;
      SdsExpression *read = pending->indirection;
      const SdsExpression *operand = (const SdsExpression *)read->value_or_left;
      unsigned int address = operand->value_or_left;
      if ( pending->flags & SDS_INCREMENT_EXPANDED )
        address = ((const SdsExpression *)address)->value_or_left;
      if ( assignment->opcode != EXPR_ASSIGN )
        continue;
      const SdsExpression *associated_read = (const SdsExpression *)assignment->value_or_left;
      if ( associated_read->opcode == EXPR_INDIRECTION && ccm_same_expression(associated_read->value_or_left, address) )
      {
        neighbor_action->kind = SDS_ACTION_COLLAPSED_INCREMENT;
        SdsExpression *previous_read = backend_copy_expression_node(read);
        *read = *assignment;
        read->value_or_left = (unsigned int)previous_read;
        copy_statement_allocation(use, neighbor);
        if ( compiler_options.dump_function_passes )
          lib_printf(str_postflag_collapse_action_index, neighbor->statement_index);
      }
    }
    else if ( neighbor_action->kind == SDS_ACTION_BLOCK_TAIL )
    {
      SdsSourceFlowBlock *block = neighbor->owner_block;
      if ( block->branch_kind != SDS_BRANCH_CONDITIONAL || block->branch_expression->opcode != EXPR_LOGICAL_NOT )
        continue;
      SdsExpression *first = (SdsExpression *)block->branch_expression->value_or_left;
      SdsExpression *second = pending->indirection;
      if ( first->opcode == EXPR_INDIRECTION && same_type_class(&first->type_header, &second->type_header)
        && ccm_same_expression(first->value_or_left, ((const SdsExpression *)second->value_or_left)->value_or_left) )
      {
        use_action = use->action_or_context;
        const SdsExpression *assignment = use_action->expression;
        if ( assignment->opcode == EXPR_ASSIGN && (SdsExpression *)assignment->value_or_left == second )
        {
          use_action->kind = SDS_ACTION_COLLAPSED_INCREMENT;
          copy_statement_allocation(neighbor, use);
          if ( compiler_options.dump_function_passes )
            lib_printf(str_preflag_ba_last_action_index, neighbor->statement_index);
          *first = *assignment;
        }
      }
    }
    else if ( neighbor_action->kind == SDS_ACTION_EXPRESSION || neighbor_action->kind == SDS_ACTION_BIND_TEMPORARY
      || neighbor_action->kind == SDS_ACTION_ASSIGN_PARAMETER )
    {
      SdsSourceStatement *increment = pending->increment_item;
      SdsAction *increment_action = increment->action_or_context;
      SdsExpression *increment_expression = increment_action->expression;
      const SdsExpression *read = pending->indirection;
      if ( increment_expression->opcode == EXPR_INCREMENT_REFERENCE && (const SdsExpression *)increment_expression->value_or_left == read )
      {
        SdsExpression *pattern = backend_copy_expression_node(read);
        const SdsExpression *address = (const SdsExpression *)read->value_or_left;
        pattern->value_or_left = (unsigned int)backend_copy_expression_node((const SdsExpression *)address->value_or_left);
        SdsExpression *occurrence = (SdsExpression *)find_single_occurrence(neighbor_action->expression, (int)pattern);
        if ( occurrence )
        {
          *occurrence = *read;
          increment_action->kind = SDS_ACTION_COLLAPSED_INCREMENT;
          if ( compiler_options.dump_function_passes )
            lib_printf(str_preflag_not_last_action_index, increment->statement_index);
          copy_statement_allocation(use, increment);
        }
      }
    }
  }

  unsigned int changed_word;
  do
    result = fold_expressions_all(block_list, 1, &changed_word);
  while ( result );
  return result;
}
