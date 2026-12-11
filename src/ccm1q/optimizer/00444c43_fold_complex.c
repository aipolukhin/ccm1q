/* 00444c43 fold_complex (BINARY_PREFIX: strings fold_complex - ...) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl push_diagnostic_position(int a1) __asm__("FUN_0041ba4c");
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern BOOL __cdecl eval_en(int a1) __asm__("FUN_0043dc2b");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_fold_complex_constant_en[] __asm__("s_fold_complex:_constant_en:_004a6af4");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a6b10[] __asm__("DAT_004a6b10");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int *__cdecl mark_label_flag2(int a1, int a2) __asm__("FUN_0044485a");
extern char str_fold_complex_en[] __asm__("s_fold_complex:_en:_004a6b14");
extern char str_into_folden_004a6b28[] __asm__("s_into_folden:_004a6b28");
extern char ccm1q_ref_004a6b38[] __asm__("DAT_004a6b38");
int __cdecl fold_complex(int block, int fold_item, int fold_expression, ccm1q_node_candidate *folded_destination, _DWORD *changed) __asm__("FUN_00444c43");

int __cdecl fold_complex(int block, int fold_item, int fold_expression, ccm1q_node_candidate *folded_destination, _DWORD *changed)
{
  int plain_constant; // [esp+Ch] [ebp-18h]
  SdsTypeHeaderCandidate target_type; // [esp+10h] [ebp-14h] BYREF
  SdsNodeCandidate *node; // [esp+18h] [ebp-Ch]
  int *source_item; // [esp+1Ch] [ebp-8h]
  int assigned_value; // [esp+20h] [ebp-4h]

  source_item = *(int **)(*(_DWORD *)(block + 20) + 12);
  if ( *(_BYTE *)(fold_expression + 10) == 51
    && ((assigned_value = *(_DWORD *)(fold_expression + 32), *(_BYTE *)(assigned_value + 10) != 8) || (*(_WORD *)(assigned_value + 8) & 8) != 0 ? (plain_constant = 0) : (plain_constant = 1),
        plain_constant) )
  {
    node = backend_copy_expression_node(*(const void **)(fold_expression + 32));
    copy_words8(&target_type, folded_destination);
    node = backend_convert_expression_type(node, &target_type);
    if ( ccm_same_expression((int)folded_destination, (int)node) )
      return 0;
    copy_words48(folded_destination, (const ccm1q_node_candidate *)node);
    push_diagnostic_position(*source_item);
    node = (SdsNodeCandidate *)item_tree((int)source_item);
    *changed |= eval_en((int)node);
    pop_diagnostic_position();
    if ( opt_5b_function_dump )
    {
      lib_printf(str_fold_complex_constant_en);
      print_hex_word(&debug_output_file, (int)folded_destination);
      lib_printf(ccm1q_ref_004a6b10);
    }
  }
  else
  {
    copy_words48(folded_destination, (const ccm1q_node_candidate *)fold_expression);
    *(_BYTE *)(*(_DWORD *)(fold_item + 16) + 21) = 29;
    mark_label_flag2(block, fold_item);
    if ( opt_5b_function_dump )
    {
      lib_printf(str_fold_complex_en);
      print_hex_word(&debug_output_file, fold_expression);
      lib_printf(str_into_folden_004a6b28);
      print_hex_word(&debug_output_file, (int)folded_destination);
      lib_printf(ccm1q_ref_004a6b38);
    }
  }
  return 1;
}
