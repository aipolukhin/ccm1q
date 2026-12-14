#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"

extern char str_ins_action2_end_of_list[];
extern char str_ins_action2_unknown_action_3[];
extern char str_ins_action2_unknown_action[];
int ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);

int ins_action2(
        SdsBasicBlock *owner,
        SdsEventHandleRecord *handle,
        SdsAction *action,
        unsigned short owner_flags)
{
  int symbol_class;
  SdsAction *position;
  SdsAction *boundary;
  char stop_back;
  char stop_forward;
  struct SdsEventHandleRecord *predecessor;
  struct SdsEventHandleRecord *anchor;

  if ( action->kind == SDS_ACTION_BIND_TEMPORARY )
  {
    anchor = handle->predecessor;
    if ( anchor )
    {
      position = *anchor->action_boundary;
    }
    else
    {
      anchor = handle;
      position = owner->first_action;
    }
    stop_forward = 0;
    while ( !stop_forward )
    {
      if ( !position )
        report_internal_error(str_ins_action2_end_of_list);
      switch ( position->kind )
      {
        case SDS_ACTION_EXPRESSION:
        case SDS_ACTION_ASSIGN_PARAMETER:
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
        case SDS_ACTION_NO_OP:
        case SDS_ACTION_CONVERT_PARAMETER:
        case SDS_ACTION_BLOCK_TAIL:
        case SDS_ACTION_SCOPE_END:
        case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
        case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
        case SDS_ACTION_ELIDED_EXPRESSION:
          stop_forward = 1;
          break;
        case SDS_ACTION_BIND_TEMPORARY:
        case SDS_ACTION_LISTING_OPEN:
        case SDS_ACTION_LISTING_SUSPEND:
        case SDS_ACTION_LISTING_RESUME:
        case SDS_ACTION_LISTING_LINES:
        case SDS_ACTION_SCOPE_BEGIN:
        case SDS_ACTION_FUNCTION_ENTRY:
          position = position->next;
          break;
        case SDS_ACTION_SOURCE_LABEL:
          if ( position->source_label->record_class == SDS_SYMBOL_SCOPE_ENTRY )
          {
            if ( anchor->scope_event_index )
              position = position->next;
            else
              stop_forward = 1;
          }
          else if ( position->source_label->record_class < SDS_SYMBOL_FUNCTION_ENTRY
                 || position->source_label->record_class > SDS_SYMBOL_LAST_STATEMENT_RECORD )
          {
            stop_forward = 1;
          }
          else
          {
            position = position->next;
          }
          break;
        default:
          report_internal_error(str_ins_action2_unknown_action_3);
          break;
      }
    }
  }
  else
  {
    position = (SdsAction *)handle->action_boundary;
    predecessor = handle->predecessor;
    if ( predecessor )
      boundary = *predecessor->action_boundary;
    else
      boundary = owner->first_action;
    stop_back = 0;
    while ( !stop_back && position != boundary )
    {
      if ( position )
      {
        switch ( position->kind )
        {
          case SDS_ACTION_EXPRESSION:
          case SDS_ACTION_ASSIGN_PARAMETER:
          case SDS_ACTION_INLINE_ASSEMBLY:
          case SDS_ACTION_LISTING_OPEN:
          case SDS_ACTION_LISTING_SUSPEND:
          case SDS_ACTION_LISTING_RESUME:
          case SDS_ACTION_LISTING_LINES:
          case SDS_ACTION_DATA_STRING:
          case SDS_ACTION_DATA_INTEGER:
          case SDS_ACTION_DATA_FLOAT:
          case SDS_ACTION_DATA_PADDING:
          case SDS_ACTION_DATA_ADDRESS:
          case SDS_ACTION_DATA_LABEL:
          case SDS_ACTION_DATA_SPACE:
          case SDS_ACTION_DECLARE_PARAMETER:
          case SDS_ACTION_CONVERT_PARAMETER:
          case SDS_ACTION_BLOCK_TAIL:
          case SDS_ACTION_SCOPE_END:
          case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
          case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
          case SDS_ACTION_COLLAPSED_INCREMENT:
            position = position->previous;
            break;
          case SDS_ACTION_BIND_TEMPORARY:
          case SDS_ACTION_VARIABLE_HOME:
          case SDS_ACTION_DECLARE_LOCAL:
          case SDS_ACTION_NO_OP:
          case SDS_ACTION_SCOPE_BEGIN:
          case SDS_ACTION_ELIDED_EXPRESSION:
          case SDS_ACTION_FUNCTION_ENTRY:
            position = position->next;
            stop_back = 1;
            break;
          case SDS_ACTION_SOURCE_LABEL:
            symbol_class = position->source_label->record_class;
            if ( symbol_class == 18 || symbol_class == 81 )
            {
              position = position->next;
              stop_back = 1;
            }
            else
            {
              position = position->previous;
            }
            break;
          default:
            report_internal_error(str_ins_action2_unknown_action);
            break;
        }
      }
      else
      {
        position = owner->first_action;
        stop_back = 1;
      }
    }
  }
  action->next = position;
  action->previous = position->previous;
  position->previous = action;
  if ( action->previous )
  {
    action->previous->next = action;
    action->previous->flags &= ~2u;
  }
  else
  {
    owner->first_action = action;
  }
  owner->flags |= owner_flags;
  return owner_flags;
}
