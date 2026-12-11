/* 0040b2ca bbl_split (BINARY_PREFIX: strings bbl_split - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_bbl_split_bn[] __asm__("s_bbl_split:_bn=_004a19d4");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_an[] __asm__("s_,_an=_004a19e4");
extern char ccm1q_ref_004a19ec[] __asm__("DAT_004a19ec");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl bbl_beg(int) __asm__("FUN_0040b50f");
extern int *__cdecl rebuild_block_items(_DWORD *original_block) __asm__("FUN_0040af9b");
extern int __cdecl bbc_hascode(int original_block) __asm__("FUN_0040a4e6");
int __cdecl bbl_split(int original_block, int first_moved_action) __asm__("FUN_0040b2ca");

int __cdecl bbl_split(int original_block, int first_moved_action)
{
  _DWORD *last_kept_action; // [esp+Ch] [ebp-10h]
  int split_block; // [esp+10h] [ebp-Ch]
  int original_tail; // [esp+14h] [ebp-8h]
  int replacement_tail; // [esp+18h] [ebp-4h]

  if ( opt_5b_function_dump )
  {
    lib_printf(str_bbl_split_bn);
    print_hex_word(&debug_output_file, original_block);
    lib_printf(str_an);
    print_hex_word(&debug_output_file, first_moved_action);
    lib_printf(ccm1q_ref_004a19ec);
  }
  split_block = bbl_beg(original_block);
  *(_DWORD *)(split_block + 4) = 10;
  last_kept_action = *(_DWORD **)(first_moved_action + 4);
  replacement_tail = *(_DWORD *)(split_block + 16);
  original_tail = *(_DWORD *)(original_block + 20);
  if ( last_kept_action )
    *last_kept_action = replacement_tail;
  else
    *(_DWORD *)(original_block + 16) = replacement_tail;
  *(_DWORD *)(replacement_tail + 4) = last_kept_action;
  *(_DWORD *)(first_moved_action + 4) = 0;
  *(_DWORD *)(split_block + 16) = first_moved_action;
  *(_DWORD *)(split_block + 20) = original_tail;
  *(_DWORD *)(original_block + 20) = replacement_tail;
  *(_BYTE *)(split_block + 36) = *(_BYTE *)(original_block + 36);
  *(_BYTE *)(original_block + 36) = 1;
  *(_DWORD *)(split_block + 40) = *(_DWORD *)(original_block + 40);
  *(_DWORD *)(split_block + 44) = *(_DWORD *)(original_block + 44);
  *(_DWORD *)(split_block + 48) = *(_DWORD *)(original_block + 48);
  *(_DWORD *)(split_block + 52) = *(_DWORD *)(original_block + 52);
  rebuild_block_items((_DWORD *)original_block);
  rebuild_block_items((_DWORD *)split_block);
  bbc_hascode(original_block);
  bbc_hascode(split_block);
  return split_block;
}
