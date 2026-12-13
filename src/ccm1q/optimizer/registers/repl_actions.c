#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int poll_break();
extern int poll_break_counter;
extern void __cdecl repl_tree(unsigned int event_index, SdsExpression *load_parent, int allow_direct);
extern char *__cdecl repl_local(int);
extern void __cdecl repl_param(SdsAction *parameter_context);
extern int __cdecl ccm_template_error(char *Source);
extern char str_unknown_action_3[];
extern int registers_taken;
extern int allocation_size;
extern long long __cdecl get_ian_asn(void *source_context);
extern int __cdecl allocate_frame_slot(SdsTypeHeader *type_header, char *Source);
extern SdsTypeHeader return_type;
extern ccm1q_expression_view *__cdecl frame_off(unsigned int, SdsTypeHeader *);
extern int __cdecl set_ian_asn(int, int, int);
int *__cdecl repl_actions(int *blocks);

int *__cdecl repl_actions(int *blocks)
{
  int *result;
  unsigned int frame_result_offset;
  SdsAction *parameter_context;
  unsigned int event_index;
  int *block;

  event_index = 0;
  result = blocks;
  for ( block = blocks; block; block = (int *)*block )
  {
    for ( parameter_context = (SdsAction *)block[4];
          parameter_context;
          parameter_context = parameter_context->next )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      switch ( parameter_context->kind )
      {
        case SDS_ACTION_EXPRESSION:
        case SDS_ACTION_COLLAPSED_INCREMENT:
          event_index = parameter_context->source_statement->statement_index;
          repl_tree(event_index, (SdsExpression *)parameter_context->payload, 1);
          break;
        case SDS_ACTION_BIND_TEMPORARY:
        case SDS_ACTION_ASSIGN_PARAMETER:
          repl_tree(event_index + 1, (SdsExpression *)parameter_context->payload, 0);
          break;
        case SDS_ACTION_INLINE_ASSEMBLY:
          event_index = parameter_context->source_statement->statement_index;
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
        case SDS_ACTION_NO_OP:
        case SDS_ACTION_CONVERT_PARAMETER:
        case SDS_ACTION_SCOPE_BEGIN:
        case SDS_ACTION_SCOPE_END:
        case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
        case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
          continue;
        case SDS_ACTION_DECLARE_LOCAL:
          repl_local((int)parameter_context);
          break;
        case SDS_ACTION_DECLARE_PARAMETER:
          repl_param(parameter_context);
          break;
        case SDS_ACTION_BLOCK_TAIL:
          event_index = parameter_context->source_statement->statement_index;
          break;
        case SDS_ACTION_ELIDED_EXPRESSION:
          event_index = parameter_context->source_statement->statement_index;
          break;
        case SDS_ACTION_FUNCTION_ENTRY:
          event_index = parameter_context->source_statement->statement_index;
          break;
        default:
          ccm_template_error(str_unknown_action_3);
          break;
      }
    }
    switch ( *((unsigned char *)block + 36) )
    {
      case 3:
      case 4:
      case 5:
        repl_tree(event_index, (SdsExpression *)block[12], 1);
        break;
      case 6:
        *((unsigned char *)block + 36) = 4;
        CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn((void *)block[7]));
        frame_result_offset = allocate_frame_slot(&return_type, 0);
        block[12] = (int)frame_off(frame_result_offset, &return_type);
        set_ian_asn(block[7], allocation_size, registers_taken);
        break;
      default:
        break;
    }
    result = (int *)*block;
  }
  return result;
}
