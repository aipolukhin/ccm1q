/* 0040b58a bbl_aexp (BINARY_PREFIX: strings bbl_aexp - ...) */
#include "ccm1q_raw.h"
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_bbl_aexp_bn[] __asm__("s_bbl_aexp:_bn=_004a1a2c");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_en_004a1a3c[] __asm__("s_,_en=_004a1a3c");
extern char ccm1q_ref_004a1a44[] __asm__("DAT_004a1a44");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int current_block __asm__("DAT_004bd66c");
extern SdsCompilerActionCandidate *__cdecl bb_aen_blk(int, SdsNodeCandidate *, int) __asm__("FUN_00407e21");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bbl_aexp[] __asm__("s_bbl_aexp_004a1a48");
int __cdecl bbl_aexp(int target_block, SdsNodeCandidate *statement_tree) __asm__("FUN_0040b58a");

int __cdecl bbl_aexp(int target_block, SdsNodeCandidate *statement_tree)
{
  int saved_block; // [esp+Ch] [ebp-8h]
  int block_after; // [esp+10h] [ebp-4h]

  clear_tree_flag_80((int)statement_tree);
  if ( opt_5b_function_dump )
  {
    lib_printf(str_bbl_aexp_bn);
    print_hex_word(&debug_output_file, target_block);
    lib_printf(str_en_004a1a3c);
    print_hex_word(&debug_output_file, (int)statement_tree);
    lib_printf(ccm1q_ref_004a1a44);
    dump_expression_node((int)statement_tree);
  }
  if ( *(_BYTE *)(target_block + 36) == 1 )
  {
    saved_block = current_block;
    current_block = target_block;
    bb_aen_blk(target_block, statement_tree, 0);
    block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    ccm_template_error(str_bbl_aexp);
  }
  return block_after;
}
