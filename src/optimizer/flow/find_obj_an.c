#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl refind_item_objects(void *, SdsExpression *);
extern int *__cdecl note_asm_operands(void *, int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_obj_an[];
extern int __cdecl clear_use_list(int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern void __cdecl note_variable_use(void *current_context, void *source_record);
extern unsigned int alias_definition_index_limit;
extern unsigned int definition_count;
extern char str_find_obj_an_bad_action[];
int __cdecl find_obj_an(int action_block, int objects_action);

int __cdecl find_obj_an(int action_block, int objects_action)
{
  SdsSymbol **parameter_slot;
  SdsSymbol *cursor;
  int size_sum;
  void *action_item;

  size_sum = 0;
  action_item = *(void **)(objects_action + 12);
  switch ( *(unsigned char *)(objects_action + 21) )
  {
    case 1:
      size_sum = refind_item_objects(action_item, *(SdsExpression **)(objects_action + 24));
      break;
    case 4:
      note_asm_operands(action_item, *(int **)(objects_action + 24));
      break;
    case 0x14:
      return size_sum;
    case 0x17:
      switch ( *(unsigned char *)(action_block + 36) )
      {
        case 0:
        case 1:
        case 2:
        case 6:
          goto clear_action_uses;
        case 3:
        case 4:
        case 5:
        case 7:
          size_sum = refind_item_objects(action_item, *(SdsExpression **)(action_block + 48));
          break;
        default:
          ccm_template_error(str_find_obj_an);
          break;
      }
      break;
    case 0x1C:
    case 0x1D:
clear_action_uses:
      clear_use_list((int)action_item);
      break;
    case 0x1E:
      cursor = (SdsSymbol *)ccm_function_descriptor(&function_type);
      while ( 1 )
      {
        parameter_slot = next_parameter_record(&cursor, &cursor);
        if ( (*parameter_slot)->record_class == SDS_SYMBOL_FORMAL_END )
          break;
        if ( ((*parameter_slot)->flags & 0x200) != 0 )
          note_variable_use(action_item, cursor);
      }
      alias_definition_index_limit = definition_count;
      break;
    default:
      ccm_template_error(str_find_obj_an_bad_action);
      break;
  }
  return size_sum;
}
