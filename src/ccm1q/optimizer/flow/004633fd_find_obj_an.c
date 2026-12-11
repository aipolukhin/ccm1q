/* 004633fd find_obj_an (BINARY_PREFIX: strings find_obj_an - ...) */
#include "ccm1q_raw.h"
extern int __cdecl refind_item_objects(void *, SdsNodeCandidate *) __asm__("FUN_00461d9d");
extern int *__cdecl note_asm_operands(void *a1, int *a2) __asm__("FUN_00462d69");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_obj_an[] __asm__("s_find_obj_an_004a8748");
extern int __cdecl clear_use_list(int) __asm__("FUN_00461c24");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern void __cdecl note_variable_use(void *current_context, void *source_record) __asm__("FUN_00461965");
extern unsigned int ccm1q_ref_004bd658 __asm__("DAT_004bd658");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern char str_find_obj_an_bad_action[] __asm__("s_find_obj_an_-_bad_action_004a8754");
int __cdecl find_obj_an(int action_block, int objects_action) __asm__("FUN_004633fd");

int __cdecl find_obj_an(int action_block, int objects_action)
{
  SdsNominalRecordCandidate **parameter_slot; // eax
  SdsNominalRecordCandidate *cursor; // [esp+1Ch] [ebp-Ch] BYREF
  int size_sum; // [esp+20h] [ebp-8h]
  void *action_item; // [esp+24h] [ebp-4h]

  size_sum = 0;
  action_item = *(void **)(objects_action + 12);
  switch ( *(_BYTE *)(objects_action + 21) )
  {
    case 1:
      size_sum = refind_item_objects(action_item, *(SdsNodeCandidate **)(objects_action + 24));
      break;
    case 4:
      note_asm_operands(action_item, *(int **)(objects_action + 24));
      break;
    case 0x14:
      return size_sum;
    case 0x17:
      switch ( *(_BYTE *)(action_block + 36) )
      {
        case 0:
        case 1:
        case 2:
        case 6:
          goto LABEL_2;
        case 3:
        case 4:
        case 5:
        case 7:
          size_sum = refind_item_objects(action_item, *(SdsNodeCandidate **)(action_block + 48));
          break;
        default:
          ccm_template_error(str_find_obj_an);
          break;
      }
      break;
    case 0x1C:
    case 0x1D:
LABEL_2:
      clear_use_list((int)action_item);
      break;
    case 0x1E:
      cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_type);
      while ( 1 )
      {
        parameter_slot = next_parameter_record(&cursor, &cursor);
        if ( (*parameter_slot)->record_class_14 == 115 )
          break;
        if ( ((*parameter_slot)->flags_08 & 0x200) != 0 )
          note_variable_use(action_item, cursor);
      }
      ccm1q_ref_004bd658 = definition_count;
      break;
    default:
      ccm_template_error(str_find_obj_an_bad_action);
      break;
  }
  return size_sum;
}
