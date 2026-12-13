#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "object_uses.h"
#include "ir_action_codes.h"

int refind_item_objects(void *, SdsExpression *);
int ccm_template_error(char *Source);
extern char str_find_obj_an[];
int clear_use_list(int);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int alias_definition_index_limit;
extern unsigned int definition_count;
extern char str_find_obj_an_bad_action[];
int find_obj_an(SdsSourceFlowBlock *block, SdsAction *action)
{
  SdsSymbol **parameter_slot;
  SdsSymbol *cursor;
  int size_sum;
  SdsSourceStatement *statement;

  size_sum = 0;
  statement = action->source_statement;
  switch ( action->kind )
  {
    case SDS_ACTION_EXPRESSION:
      size_sum = refind_item_objects(statement, action->expression);
      break;
    case SDS_ACTION_INLINE_ASSEMBLY:
      note_asm_operands(statement, action->first_asm_text_record);
      break;
    case SDS_ACTION_NO_OP:
      return size_sum;
    case SDS_ACTION_BLOCK_TAIL:
      switch ( block->branch_kind )
      {
        case SDS_BRANCH_NONE:
        case SDS_BRANCH_FALL_THROUGH:
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_RETURN_MEMORY:
          goto clear_action_uses;
        case SDS_BRANCH_CONDITIONAL:
        case SDS_BRANCH_RETURN_VALUE:
        case SDS_BRANCH_SWITCH:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          size_sum = refind_item_objects(statement, block->branch_expression);
          break;
        default:
          ccm_template_error(str_find_obj_an);
          break;
      }
      break;
    case SDS_ACTION_COLLAPSED_INCREMENT:
    case SDS_ACTION_ELIDED_EXPRESSION:
clear_action_uses:
      clear_use_list((int)statement);
      break;
    case SDS_ACTION_FUNCTION_ENTRY:
      cursor = (SdsSymbol *)ccm_function_descriptor(&function_type);
      while ( 1 )
      {
        parameter_slot = next_parameter_record(&cursor, &cursor);
        if ( (*parameter_slot)->record_class == SDS_SYMBOL_FORMAL_END )
          break;
        if ( ((*parameter_slot)->flags & SDS_SYMBOL_FORMAL_PARAMETER) != 0 )
          note_variable_use(statement, cursor);
      }
      alias_definition_index_limit = definition_count;
      break;
    default:
      ccm_template_error(str_find_obj_an_bad_action);
      break;
  }
  return size_sum;
}
