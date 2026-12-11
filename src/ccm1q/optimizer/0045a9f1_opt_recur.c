/* 0045a9f1 opt_recur (BINARY_PREFIX: strings opt_recur - ...) */
#include "ccm1q_raw.h"
typedef struct ccm_recur_slot24 ccm_recur_slot24;
/* 128 */
#pragma pack(push, 4)
struct ccm_recur_slot24
{
  unsigned int formal_record;
  unsigned int formal_variable;
  unsigned int argument;
  unsigned int formal_read;
  unsigned int target;
  unsigned __int8 through_temporary;
  unsigned __int8 pad[3];
};
#pragma pack(pop)
extern char opt_74 __asm__("DAT_004be6b4");
extern char has_inline_asm __asm__("DAT_004be87c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_opt_recur_no_barg[] __asm__("s_opt_recur_-_no_barg_004a8054");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern int __cdecl count_expression_occurrences(SdsNodeCandidate *node, int) __asm__("FUN_00420b3b");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl convert_argument_to_formal(_DWORD *, int) __asm__("FUN_0045b115");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsCompilerActionCandidate *__cdecl add_svstk_push(int, int) __asm__("FUN_00407d51");
extern int __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern SdsCompilerActionCandidate *__cdecl bb_iexp_an(int, int, int) __asm__("FUN_00407b38");
extern SdsCompilerActionCandidate *__cdecl add_svstk_pop(int, int) __asm__("FUN_00407d96");
int __cdecl opt_recur(int flow_block, int flow_statement, int call_node) __asm__("FUN_0045a9f1");

int __cdecl opt_recur(int flow_block, int flow_statement, int call_node)
{
  SdsNodeCandidate *formal_variable_node; // eax
  SdsNodeCandidate *formal_read_node; // eax
  SdsNodeCandidate *argument_temporary; // eax
  unsigned int effect_tree; // [esp+10h] [ebp-1D0h]
  SdsNodeCandidate *saved_assignment_value; // [esp+14h] [ebp-1CCh]
  SdsNodeCandidate *saved_assignment; // [esp+18h] [ebp-1C8h]
  SdsNodeCandidate *argument_target; // [esp+1Ch] [ebp-1C4h]
  SdsNodeCandidate *argument_assignment; // [esp+20h] [ebp-1C0h]
  SdsNodeCandidate *argument_value; // [esp+24h] [ebp-1BCh]
  SdsTypeHeaderCandidate formal_type; // [esp+28h] [ebp-1B8h] BYREF
  int k; // [esp+30h] [ebp-1B0h]
  int j; // [esp+34h] [ebp-1ACh]
  SdsNominalRecordCandidate *formal_parameter_record; // [esp+38h] [ebp-1A8h]
  SdsNominalRecordCandidate *function_descriptor; // [esp+3Ch] [ebp-1A4h]
  SdsNominalRecordCandidate *cursor; // [esp+40h] [ebp-1A0h] BYREF
  SdsNodeCandidate *argument_effects; // [esp+44h] [ebp-19Ch]
  ccm_recur_slot24 recursion_slots[16]; // [esp+48h] [ebp-198h]
  int formal_count; // [esp+1C8h] [ebp-18h]
  unsigned int argument_list; // [esp+1CCh] [ebp-14h]
  SdsTypeHeaderCandidate callee_type; // [esp+1D0h] [ebp-10h] BYREF
  _DWORD *callee_node; // [esp+1D8h] [ebp-8h]
  SdsNodeCandidate *own_function_value; // [esp+1DCh] [ebp-4h]

  if ( !opt_74 || has_inline_asm )
    return 0;
  if ( *(_BYTE *)(call_node + 10) == 31 )
  {
    callee_node = *(_DWORD **)(call_node + 28);
    argument_list = 0;
  }
  else
  {
    callee_node = *(_DWORD **)(call_node + 32);
    argument_list = *(_DWORD *)(call_node + 28);
  }
  copy_words8(&callee_type, callee_node);
  own_function_value = make_symbol_value((SdsDerivationEntryCandidate *)current_function_symbol, &callee_type, 0);
  if ( !ccm_same_expression((int)callee_node, (int)own_function_value) )
    return 0;
  if ( !argument_list )
    return 1;
  if ( *(_BYTE *)(argument_list + 10) == 49 )
  {
    argument_effects = *(SdsNodeCandidate **)(argument_list + 32);
    argument_list = *(_DWORD *)(argument_list + 28);
  }
  else
  {
    argument_effects = nullptr;
  }
  if ( *(_BYTE *)(argument_list + 10) != 50 && *(_BYTE *)(argument_list + 10) != 33 )
    return 0;
  function_descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_opt_recur_no_barg);
  cursor = function_descriptor;
  for ( formal_count = 0; ; ++formal_count )
  {
    formal_parameter_record = *next_parameter_record(&cursor, &cursor);
    if ( formal_parameter_record->record_class_14 == 115 || (formal_parameter_record->flags_08 & 0x400) != 0 || formal_count >= 16 )
      break;
    recursion_slots[formal_count].formal_record = (unsigned int)cursor;
  }
  if ( formal_parameter_record->record_class_14 != 115 || (formal_parameter_record->flags_04 & 1) != 0 )
    return 0;
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( j )
    {
      if ( *(_BYTE *)(argument_list + 10) != 50 )
        return 0;
      recursion_slots[j].argument = *(_DWORD *)(argument_list + 28);
      argument_list = *(_DWORD *)(argument_list + 32);
    }
    else
    {
      recursion_slots[0].argument = argument_list;
    }
    if ( *(_BYTE *)(recursion_slots[j].argument + 10) != 33 )
      return 0;
  }
  for ( j = 0; formal_count > j; ++j )
  {
    formal_variable_node = make_variable_node(recursion_slots[j].formal_record);
    recursion_slots[j].formal_variable = (unsigned int)formal_variable_node;
    for ( k = 0; j > k && !count_expression_occurrences((SdsNodeCandidate *)recursion_slots[k].argument, recursion_slots[j].formal_variable); ++k )
      ;
    formal_read_node = make_indirection((SdsNodeCandidate *)recursion_slots[j].formal_variable);
    recursion_slots[j].formal_read = (unsigned int)formal_read_node;
    if ( j == k && argument_effects && count_expression_occurrences(argument_effects, recursion_slots[j].formal_variable) )
      k = j + 1;
    if ( j == k )
    {
      recursion_slots[j].through_temporary = 0;
      recursion_slots[j].target = recursion_slots[j].formal_read;
    }
    else
    {
      copy_words8(&formal_type, (_DWORD *)recursion_slots[j].formal_read);
      recursion_slots[j].through_temporary = 1;
      argument_temporary = make_temporary(&formal_type);
      recursion_slots[j].target = (unsigned int)argument_temporary;
    }
  }
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( recursion_slots[j].through_temporary )
      argument_target = copy_expression_tree((_DWORD *)recursion_slots[j].target);
    else
      argument_target = (SdsNodeCandidate *)recursion_slots[j].target;
    argument_value = convert_argument_to_formal(argument_target, *(_DWORD *)(recursion_slots[j].argument + 28));
    argument_assignment = make_assignment(51, argument_target, argument_value);
    add_svstk_push(flow_block, flow_statement);
    clear_tree_flag_80((int)argument_assignment);
    bb_iexp_an(flow_block, flow_statement, (int)argument_assignment);
    add_svstk_pop(flow_block, flow_statement);
  }
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( recursion_slots[j].through_temporary )
    {
      saved_assignment_value = convert_argument_to_formal((_DWORD *)recursion_slots[j].formal_read, recursion_slots[j].target);
      saved_assignment = make_assignment(51, (SdsNodeCandidate *)recursion_slots[j].formal_read, saved_assignment_value);
      add_svstk_push(flow_block, flow_statement);
      clear_tree_flag_80((int)saved_assignment);
      bb_iexp_an(flow_block, flow_statement, (int)saved_assignment);
      add_svstk_pop(flow_block, flow_statement);
    }
  }
  if ( argument_effects )
  {
    add_svstk_push(flow_block, flow_statement);
    while ( argument_effects->opcode == 49 )
    {
      effect_tree = argument_effects->value_or_left_1c;
      argument_effects = (SdsNodeCandidate *)argument_effects->value_hi_or_right_20;
      clear_tree_flag_80(effect_tree);
      bb_iexp_an(flow_block, flow_statement, effect_tree);
    }
    clear_tree_flag_80((int)argument_effects);
    bb_iexp_an(flow_block, flow_statement, (int)argument_effects);
    add_svstk_pop(flow_block, flow_statement);
  }
  return 1;
}
