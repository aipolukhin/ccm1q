/* 0040b50f bbl_beg (BINARY_PREFIX: strings bbl_beg - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_bbl_beg_bn[] __asm__("s_bbl_beg:_bn=_004a1a18");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004a1a28[] __asm__("DAT_004a1a28");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int current_block __asm__("DAT_004bd66c");
extern int bb_beg() __asm__("FUN_00407a5a");
int __cdecl bbl_beg(int predecessor_block) __asm__("FUN_0040b50f");

int __cdecl bbl_beg(int predecessor_block)
{
  int result; // eax
  int saved_current_block; // [esp+Ch] [ebp-8h]

  if ( opt_5b_function_dump )
  {
    lib_printf(str_bbl_beg_bn);
    print_hex_word(&debug_output_file, predecessor_block);
    lib_printf(ccm1q_ref_004a1a28);
  }
  saved_current_block = current_block;
  current_block = predecessor_block;
  result = bb_beg();
  current_block = saved_current_block;
  *(_DWORD *)(result + 4) |= 8u;
  return result;
}
