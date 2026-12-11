/* 00444466 fold_exp (BINARY_PREFIX: strings Fold_exp - ...) */
#include "ccm1q_raw.h"
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fold_exp[] __asm__("s_fold_exp_004a6a94");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int a2) __asm__("FUN_00420bbd");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern BOOL __cdecl eval_en(int a1) __asm__("FUN_0043dc2b");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_fold_exp_action[] __asm__("s_Fold_exp:_action:_004a6aa0");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a6ab4[] __asm__("DAT_004a6ab4");
extern char str_into_004a6ab8[] __asm__("s_into_004a6ab8");
extern char ccm1q_ref_004a6ac0[] __asm__("DAT_004a6ac0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
int __cdecl fold_exp(int block, int fold_item, int use_record) __asm__("FUN_00444466");

int __cdecl fold_exp(int block, int fold_item, int use_record)
{
  int use_tree; // eax
  int action; // [esp+Ch] [ebp-1Ch]
  SdsTypeHeaderCandidate target_type; // [esp+10h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *assigned_value; // [esp+18h] [ebp-10h]
  SdsTypeHeaderCandidate *second; // [esp+1Ch] [ebp-Ch]
  SdsTypeHeaderCandidate *first; // [esp+20h] [ebp-8h]
  int use_item; // [esp+24h] [ebp-4h]

  second = (SdsTypeHeaderCandidate *)item_tree(fold_item);
  use_item = *(_DWORD *)(use_record + 4);
  first = (SdsTypeHeaderCandidate *)item_tree(use_item);
  if ( !second || !first )
    ccm_template_error(str_fold_exp);
  first = (SdsTypeHeaderCandidate *)find_single_occurrence((SdsNodeCandidate *)first, (int)second[3].derivation_table);
  if ( !first || !same_type_class(first, second) )
    return 0;
  assigned_value = *(SdsTypeHeaderCandidate **)&second[4].kind_qualifiers;
  copy_words8(&target_type, first);
  if ( !same_type_class(&target_type, assigned_value) )
    assigned_value = (SdsTypeHeaderCandidate *)convert_for_address((SdsNodeCandidate *)assigned_value, &target_type);
  qmemcpy(first, assigned_value, 0x30u);
  use_tree = item_tree(use_item);
  eval_en(use_tree);
  *(_BYTE *)(*(_DWORD *)(fold_item + 16) + 21) = 29;
  if ( opt_5b_function_dump )
  {
    action = *(_DWORD *)(fold_item + 16);
    lib_printf(str_fold_exp_action);
    print_hex_word(&debug_output_file, action);
    lib_printf(ccm1q_ref_004a6ab4);
    print_hex_word(&debug_output_file, *(_DWORD *)&second[4].kind_qualifiers);
    lib_printf(str_into_004a6ab8);
    print_hex_word(&debug_output_file, (int)first);
    lib_printf(ccm1q_ref_004a6ac0);
  }
  return 1;
}
