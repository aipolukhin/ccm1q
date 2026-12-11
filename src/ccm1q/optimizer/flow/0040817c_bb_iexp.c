/* 0040817c bb_iexp (BINARY_TAG: string "Adding expression in bb_iexp to action") */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_adding_expression_in_bb_iexp_to_a[] __asm__("s_Adding_expression_in_bb_iexp_to_a_004a1844");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a186c[] __asm__("DAT_004a186c");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5e __asm__("DAT_004be69e");
extern int __cdecl return_third(int, int, int) __asm__("FUN_00472b37");
extern _DWORD *__cdecl new_item(int, int) __asm__("FUN_0040af4d");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
SdsCompilerActionCandidate *__cdecl bb_iexp(_DWORD *block, int expression) __asm__("FUN_0040817c");

SdsCompilerActionCandidate *__cdecl bb_iexp(_DWORD *block, int expression)
{
  SdsCompilerActionCandidate *expression_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  if ( opt_5e )
  {
    lib_printf(str_adding_expression_in_bb_iexp_to_a);
    print_hex_word(&debug_output_file, (int)output);
    lib_printf(ccm1q_ref_004a186c);
    dump_expression_node(expression);
  }
  expression_action = output;
  output->kind_15 = 1;
  expression_action->polymorphic_payload_18 = return_third((int)block, (int)output, expression);
  expression_action->polymorphic_0c = (unsigned int)new_item((int)block, (int)output);
  insert_action_before_tail(block, (int)output, 0x18u);
  return output;
}
