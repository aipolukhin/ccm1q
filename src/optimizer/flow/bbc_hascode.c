#include "compiler_abi.h"
#include "ir_action_codes.h"

int ccm_template_error(char *Source);
extern char str_bbc_hascode_unknown_action[];
int bbc_hascode(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsAction *action;
  int has_code;

  has_code = 0;
  for ( action = block->first_action; !has_code && action; action = action->next )
  {
    switch ( action->kind )
    {
      case SDS_ACTION_EXPRESSION:
      case SDS_ACTION_BIND_TEMPORARY:
      case SDS_ACTION_ASSIGN_PARAMETER:
      case SDS_ACTION_INLINE_ASSEMBLY:
      case SDS_ACTION_CONVERT_PARAMETER:
        has_code = 1;
        break;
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
      case SDS_ACTION_BLOCK_TAIL:
      case SDS_ACTION_SCOPE_BEGIN:
      case SDS_ACTION_SCOPE_END:
      case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
      case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
      case SDS_ACTION_COLLAPSED_INCREMENT:
      case SDS_ACTION_ELIDED_EXPRESSION:
      case SDS_ACTION_FUNCTION_ENTRY:
        continue;
      default:
        ccm_template_error(str_bbc_hascode_unknown_action);
        break;
    }
  }
  if ( has_code )
    block->flags |= SDS_BLOCK_HAS_CODE;
  else
    block->flags &= ~SDS_BLOCK_HAS_CODE;
  return has_code;
}
