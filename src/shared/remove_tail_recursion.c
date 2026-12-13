#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_evaluation.h"
#include "ir_action_codes.h"

int poll_break(void);
extern int poll_break_counter;
void set_jump_target(int block, int destination);
int bbc_hascode(int block);

void remove_tail_recursion(SdsSourceFlowBlock *entry, SdsSourceFlowBlock *exit_block)
{
  for ( SdsSourceFlowBlock *block = entry; block; block = block->next )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    if ( block->branch_kind == SDS_BRANCH_RETURN_VALUE )
    {
      SdsExpression *return_value = block->branch_expression;
      SdsAction *action = block->last_action;
      int return_from_action = 0;
      if ( !return_value )
      {
        for ( action = action->previous; action && !action->source_statement; action = action->previous )
          ;
        if ( action && action->kind == SDS_ACTION_EXPRESSION )
        {
          return_value = action->expression;
          return_from_action = 1;
        }
      }
      if ( return_value && (backend_opcode_class_flags[return_value->opcode] & EXPR_CLASS_CALL)
        && block != entry && opt_recur(block, action, return_value) )
      {
        if ( return_from_action )
          action->kind = SDS_ACTION_NO_OP;
        else
          block->branch_expression = 0;
        block->branch_kind = SDS_BRANCH_JUMP;
        set_jump_target((int)block, (int)entry->next);
        bbc_hascode((int)block);
      }
      else
      {
        set_jump_target((int)block, (int)exit_block);
        if ( block->branch_kind == SDS_BRANCH_RETURN_VALUE && !block->branch_expression )
          block->branch_kind = SDS_BRANCH_JUMP;
      }
    }
    else if ( block->branch_kind == SDS_BRANCH_RETURN_MEMORY )
    {
      set_jump_target((int)block, (int)exit_block);
    }
  }
}
