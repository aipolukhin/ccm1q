#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "tail_merging.h"

int ccm_template_error(char *Source);
extern char str_an_merge_unknown_action[];
SdsAction *an_merge(SdsAction *start_action)
{
  SdsAction *result;
  SdsAction *merge_action;
  SdsAction *previous_action;

  merge_action = start_action;
  previous_action = start_action->previous;
  for ( ;; )
  {
    if ( !previous_action )
      return merge_action;
    switch ( previous_action->kind )
    {
      case SDS_ACTION_EXPRESSION:
      case SDS_ACTION_BIND_TEMPORARY:
      case SDS_ACTION_ASSIGN_PARAMETER:
        result = merge_action;
        break;
      case SDS_ACTION_INLINE_ASSEMBLY:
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
      case SDS_ACTION_CONVERT_PARAMETER:
      case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
      case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
      case SDS_ACTION_FUNCTION_ENTRY:
        result = merge_action;
        break;
      case SDS_ACTION_SOURCE_LABEL:
      case SDS_ACTION_LISTING_OPEN:
      case SDS_ACTION_LISTING_SUSPEND:
      case SDS_ACTION_LISTING_RESUME:
      case SDS_ACTION_LISTING_LINES:
      case SDS_ACTION_NO_OP:
      case SDS_ACTION_BLOCK_TAIL:
      case SDS_ACTION_SCOPE_BEGIN:
      case SDS_ACTION_SCOPE_END:
      case SDS_ACTION_COLLAPSED_INCREMENT:
      case SDS_ACTION_ELIDED_EXPRESSION:
        merge_action = previous_action;
        previous_action = previous_action->previous;
        continue;
      default:
        ccm_template_error(str_an_merge_unknown_action);
        continue;
    }
    break;
  }
  return result;
}
