/* 00407b38 bb_iexp_an (BINARY_TAG: string "Inserting expression in bb_iexp_an before action") */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_inserting_expression_in_bb_iexp[] __asm__("s_Inserting_expression_in_bb_iexp__004a1798");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a17cc[] __asm__("DAT_004a17cc");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5e __asm__("DAT_004be69e");
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl return_third(int, int, int) __asm__("FUN_00472b37");
extern _DWORD *__cdecl new_item(int, int) __asm__("FUN_0040af4d");
extern int __cdecl insert_action_before(int, int, _DWORD *, unsigned __int16) __asm__("FUN_00408c1f");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
SdsCompilerActionCandidate *__cdecl bb_iexp_an(int block, int anchor_action, int expression) __asm__("FUN_00407b38");

SdsCompilerActionCandidate *__cdecl bb_iexp_an(int block, int anchor_action, int expression)
{
  SdsCompilerActionCandidate *expression_action; // [esp+Ch] [ebp-Ch]
  int *anchor_diagnostic_position; // [esp+10h] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+14h] [ebp-4h] BYREF

  if ( opt_5e )
  {
    lib_printf(str_inserting_expression_in_bb_iexp);
    print_hex_word(&debug_output_file, anchor_action);
    lib_printf(ccm1q_ref_004a17cc);
    dump_expression_node(expression);
  }
  anchor_diagnostic_position = *(int **)(anchor_action + 12);
  if ( anchor_diagnostic_position )
    push_diagnostic_position(*anchor_diagnostic_position);
  alloc_action(&output);
  expression_action = output;
  output->kind_15 = 1;
  expression_action->polymorphic_payload_18 = return_third(block, (int)output, expression);
  expression_action->polymorphic_0c = (unsigned int)new_item(block, (int)output);
  insert_action_before(block, anchor_action, output, 0x18u);
  if ( anchor_diagnostic_position )
    pop_diagnostic_position();
  return output;
}
