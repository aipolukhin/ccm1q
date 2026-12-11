/* 0040b42d bbl_ebcc (BINARY_PREFIX: strings bbl_ebcc - ...) */
#include "ccm1q_raw.h"
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_bbl_ebcc_bn[] __asm__("s_bbl_ebcc:_bn=_004a19f0");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_en_004a1a00[] __asm__("s_,_en=_004a1a00");
extern char ccm1q_ref_004a1a08[] __asm__("DAT_004a1a08");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl bb_ebcc(ccm1q_node_candidate *) __asm__("FUN_00408da0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bbl_ebcc[] __asm__("s_bbl_ebcc_004a1a0c");
int __cdecl bbl_ebcc(int branch_block, ccm1q_node_candidate *condition, _DWORD *block_after) __asm__("FUN_0040b42d");

int __cdecl bbl_ebcc(int branch_block, ccm1q_node_candidate *condition, _DWORD *block_after)
{
  int saved_block; // [esp+Ch] [ebp-8h]
  int true_jump; // [esp+10h] [ebp-4h]

  clear_tree_flag_80((int)condition);
  if ( opt_5b_function_dump )
  {
    lib_printf(str_bbl_ebcc_bn);
    print_hex_word(&debug_output_file, branch_block);
    lib_printf(str_en_004a1a00);
    print_hex_word(&debug_output_file, (int)condition);
    lib_printf(ccm1q_ref_004a1a08);
    dump_expression_node((int)condition);
  }
  if ( *(_BYTE *)(branch_block + 36) == 1 )
  {
    saved_block = current_block;
    current_block = branch_block;
    true_jump = bb_ebcc(condition);
    *block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    ccm_template_error(str_bbl_ebcc);
  }
  return true_jump;
}
