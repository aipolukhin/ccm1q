/* 004055af repl_param (BINARY_PREFIX: strings repl_param - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_repl_param[] __asm__("s_repl_param_004a1668");
extern int frame_link_bytes __asm__("DAT_004bc480");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern void __cdecl get_local_data(SdsSourceVariableAnalysisCandidate *source_analysis, unsigned int event_index, signed __int8 *location_class, unsigned int *location_value) __asm__("FUN_0047b8af");
extern char str_repl_param_2[] __asm__("s_repl_param_-_2_004a1674");
extern int __cdecl make_register_node(int, _DWORD *) __asm__("FUN_00455541");
extern int __cdecl frame_off(int, int) __asm__("FUN_00455426");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern _DWORD __cdecl make_assignment(int, int, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487e73");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
void __cdecl repl_param(SdsCompilerActionCandidate *parameter_context) __asm__("FUN_004055af");

void __cdecl repl_param(SdsCompilerActionCandidate *parameter_context)
{
  _BYTE *parameter_address; // eax
  unsigned int register_assignment; // eax
  _BYTE *parameter_home_address; // eax
  _BYTE *passed_address; // eax
  SdsNodeCandidate *passed_value; // eax
  unsigned int promoted_assignment; // eax
  _BYTE promoted_type[8]; // [esp+Ch] [ebp-3Ch] BYREF
  int parameter_target; // [esp+14h] [ebp-34h]
  SdsTypeHeaderCandidate target_type; // [esp+18h] [ebp-30h] BYREF
  SdsNodeCandidate *converted_value; // [esp+20h] [ebp-28h]
  int register_target; // [esp+24h] [ebp-24h]
  SdsNodeCandidate *parameter_read; // [esp+28h] [ebp-20h]
  SdsCompilerActionCandidate *context; // [esp+2Ch] [ebp-1Ch]
  signed __int8 location_class[4]; // [esp+30h] [ebp-18h] BYREF
  struct SdsCompilerActionCandidate *entry_action; // [esp+34h] [ebp-14h]
  SdsSourceVariableAnalysisCandidate *parameter_analysis; // [esp+38h] [ebp-10h]
  SdsSourceVariableAnalysisCandidate *source_analysis; // [esp+3Ch] [ebp-Ch]
  unsigned int location_value; // [esp+40h] [ebp-8h] BYREF
  struct SdsCompilerActionCandidate *next; // [esp+44h] [ebp-4h]

  context = parameter_context;
  source_analysis = (SdsSourceVariableAnalysisCandidate *)parameter_context->polymorphic_payload_18;
  if ( !source_analysis )
    ccm_template_error(str_repl_param);
  if ( frame_pointer_mode == 1 || frame_pointer_mode == 2 )
    source_analysis->parameter_offset_28 -= frame_link_bytes;
  if ( source_analysis->storage_class_14 == 102 )
  {
    get_local_data(source_analysis, 0, location_class, &location_value);
  }
  else
  {
    location_class[0] = source_analysis->storage_class_14;
    location_value = source_analysis->storage_value_04;
  }
  parameter_analysis = source_analysis;
  next = context->next;
  if ( !next )
    ccm_template_error(str_repl_param_2);
  entry_action = next;
  next->polymorphic_0c = 0;
  if ( location_class[0] )
  {
    if ( entry_action->kind_15 == 20 )
    {
      if ( location_class[0] == 97 )
      {
        entry_action->kind_15 = 3;
        register_target = make_register_node(location_value, &parameter_analysis->type_header.kind_qualifiers);
        parameter_address = (_BYTE *)frame_off(parameter_analysis->parameter_offset_28, (int)&parameter_analysis->type_header);
        parameter_read = (SdsNodeCandidate *)make_indirection(parameter_address);
        register_assignment = make_assignment(51, register_target, parameter_read);
        entry_action->polymorphic_payload_18 = register_assignment;
      }
    }
    else if ( entry_action->kind_15 == 21 )
    {
      copy_words8(&target_type, &parameter_analysis->type_header.kind_qualifiers);
      promoted_type[0] = argument_promotion_code(&target_type);
      promoted_type[1] = 0;
      if ( location_class[0] == 97 )
      {
        parameter_target = make_register_node(location_value, &target_type);
      }
      else
      {
        parameter_home_address = (_BYTE *)frame_off(source_analysis->parameter_offset_28, (int)&target_type);
        parameter_target = make_indirection(parameter_home_address);
      }
      passed_address = (_BYTE *)frame_off(source_analysis->parameter_offset_28, (int)promoted_type);
      passed_value = (SdsNodeCandidate *)make_indirection(passed_address);
      converted_value = backend_convert_expression_type(passed_value, &target_type);
      entry_action->kind_15 = 3;
      promoted_assignment = make_assignment(51, parameter_target, converted_value);
      entry_action->polymorphic_payload_18 = promoted_assignment;
    }
  }
  else
  {
    entry_action->kind_15 = 20;
  }
}
