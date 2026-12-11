/* 004450a3 fold_intermediate (BINARY_PREFIX: strings fold_intermediate - ...) */
#include "ccm1q_raw.h"
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int *__cdecl mark_label_flag2(int, int) __asm__("FUN_0044485a");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_fold_intermediate_en[] __asm__("s_fold_intermediate:_en:_004a6b4c");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_into_folden_004a6b64[] __asm__("s_into_folden:_004a6b64");
extern char ccm1q_ref_004a6b74[] __asm__("DAT_004a6b74");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern BOOL __cdecl eval_en(ccm1q_node_candidate *destination) __asm__("FUN_0043dc2b");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
int __cdecl fold_intermediate(int block, int fold_item, int fold_expression, ccm1q_node_candidate *destination, _DWORD *changed) __asm__("FUN_004450a3");

int __cdecl fold_intermediate(int block, int fold_item, int fold_expression, ccm1q_node_candidate *destination, _DWORD *changed)
{
  int *source_item; // [esp+Ch] [ebp-8h]
  ccm1q_node_candidate *source; // [esp+10h] [ebp-4h]

  copy_words48(destination, *(ccm1q_node_candidate **)(fold_expression + 32));
  *(_BYTE *)(*(_DWORD *)(fold_item + 16) + 21) = 29;
  mark_label_flag2(block, fold_item);
  if ( opt_5b_function_dump )
  {
    lib_printf(str_fold_intermediate_en);
    print_hex_word(&debug_output_file, fold_expression);
    lib_printf(str_into_folden_004a6b64);
    print_hex_word(&debug_output_file, (int)destination);
    lib_printf(ccm1q_ref_004a6b74);
  }
  source_item = *(int **)(block + 28);
  push_diagnostic_position(*source_item);
  source = (ccm1q_node_candidate *)item_tree((int)source_item);
  if ( !has_side_effects((int)source) )
    *changed |= eval_en(source);
  return pop_diagnostic_position();
}
