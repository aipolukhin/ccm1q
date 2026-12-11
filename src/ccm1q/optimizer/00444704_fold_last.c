/* 00444704 fold_last (BINARY_PREFIX: strings Fold_last - ...) */
#include "ccm1q_raw.h"
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fold_last[] __asm__("s_fold_last_004a6ac4");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int a2) __asm__("FUN_00420bbd");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern int *__cdecl mark_label_flag2(int, int) __asm__("FUN_0044485a");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_fold_last_action[] __asm__("s_Fold_last:_action:_004a6ad0");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a6ae4[] __asm__("DAT_004a6ae4");
extern char str_into_004a6ae8[] __asm__("s_into_004a6ae8");
extern char ccm1q_ref_004a6af0[] __asm__("DAT_004a6af0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
int __cdecl fold_last(int fold_block, int definition_item, int use_reference) __asm__("FUN_00444704");

int __cdecl fold_last(int fold_block, int definition_item, int use_reference)
{
  int definition_action; // [esp+Ch] [ebp-10h]
  SdsTypeHeaderCandidate *assignment_node; // [esp+10h] [ebp-Ch]
  SdsNodeCandidate *use_tree; // [esp+14h] [ebp-8h]
  SdsTypeHeaderCandidate *target_occurrence; // [esp+14h] [ebp-8h]

  assignment_node = (SdsTypeHeaderCandidate *)item_tree(definition_item);
  use_tree = (SdsNodeCandidate *)item_tree(*(_DWORD *)(use_reference + 4));
  if ( !assignment_node || !use_tree )
    ccm_template_error(str_fold_last);
  target_occurrence = (SdsTypeHeaderCandidate *)find_single_occurrence(use_tree, (int)assignment_node[3].derivation_table);
  if ( !target_occurrence || !same_type_class(target_occurrence, assignment_node) )
    return 0;
  qmemcpy(target_occurrence, assignment_node, 0x30u);
  mark_label_flag2(fold_block, definition_item);
  *(_BYTE *)(*(_DWORD *)(definition_item + 16) + 21) = 29;
  if ( opt_5b_function_dump )
  {
    definition_action = *(_DWORD *)(definition_item + 16);
    lib_printf(str_fold_last_action);
    print_hex_word(&debug_output_file, definition_action);
    lib_printf(ccm1q_ref_004a6ae4);
    print_hex_word(&debug_output_file, (int)assignment_node);
    lib_printf(str_into_004a6ae8);
    print_hex_word(&debug_output_file, (int)target_occurrence);
    lib_printf(ccm1q_ref_004a6af0);
  }
  return 1;
}
