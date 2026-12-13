#include "compiler_abi.h"
#include "ir_action_codes.h"

unsigned int *unlink_action(int, int *);
int clear_use_list(int);
int ccm_template_error(char *Source);
extern char str_unknown_action_2[];
int bbc_hascode(int);
int remove_code(int block_address, int action_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsAction *action = (SdsAction *)action_address;
  SdsSourceStatement *statement;
  SdsAction *next_action;

  if ( (block->flags & SDS_BLOCK_HAS_CODE) != 0 )
  {
    if ( !action )
      action = block->first_action;
    while ( action )
    {
      switch ( action->kind )
      {
        case SDS_ACTION_EXPRESSION:
        case SDS_ACTION_BIND_TEMPORARY:
        case SDS_ACTION_ASSIGN_PARAMETER:
        case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
        case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
        case SDS_ACTION_COLLAPSED_INCREMENT:
        case SDS_ACTION_ELIDED_EXPRESSION:
          next_action = action->next;
          unlink_action(block_address, (int *)action);
          statement = action->source_statement;
          if ( statement )
            clear_use_list((int)statement);
          action = next_action;
          break;
        case SDS_ACTION_INLINE_ASSEMBLY:
        case SDS_ACTION_SOURCE_LABEL:
        case SDS_ACTION_LISTING_OPEN:
        case SDS_ACTION_LISTING_SUSPEND:
        case SDS_ACTION_LISTING_RESUME:
        case SDS_ACTION_LISTING_LINES:
        case SDS_ACTION_VARIABLE_HOME:
        case SDS_ACTION_DATA_STRING:
        case SDS_ACTION_DATA_INTEGER:
        case SDS_ACTION_DATA_FLOAT:
        case SDS_ACTION_DATA_PADDING:
        case SDS_ACTION_DATA_ADDRESS:
        case SDS_ACTION_DATA_LABEL:
        case SDS_ACTION_DATA_SPACE:
        case SDS_ACTION_DECLARE_LOCAL:
        case SDS_ACTION_DECLARE_PARAMETER:
        case SDS_ACTION_NO_OP:
        case SDS_ACTION_CONVERT_PARAMETER:
        case SDS_ACTION_BLOCK_TAIL:
        case SDS_ACTION_SCOPE_BEGIN:
        case SDS_ACTION_SCOPE_END:
        case SDS_ACTION_FUNCTION_ENTRY:
          action = action->next;
          break;
        default:
          ccm_template_error(str_unknown_action_2);
          break;
      }
    }
  }
  block->branch_kind = SDS_BRANCH_NONE;
  block->branch_target = 0;
  return bbc_hascode(block_address);
}
