/* 00461d9d refind_item_objects (READ: rfind_objects on an item's new tree) */
#include "ccm1q_raw.h"
extern void *current_use_context __asm__("DAT_004b8790");
extern _DWORD __cdecl clear_use_list(void *) __asm__("FUN_00461c24");
extern int __cdecl rfind_objects(SdsNodeCandidate *type_header, int, int, SdsNodeCandidate *, int, int) __asm__("FUN_00461dfb");
extern void __cdecl dump_indexed_action_details(const SdsSourceStatementCandidate *) __asm__("FUN_004636a7");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
int __cdecl refind_item_objects(void *item_handle, SdsNodeCandidate *objects_tree) __asm__("FUN_00461d9d");

int __cdecl refind_item_objects(void *item_handle, SdsNodeCandidate *objects_tree)
{
  int size_sum; // [esp+Ch] [ebp-4h]

  current_use_context = item_handle;
  clear_use_list(item_handle);
  size_sum = rfind_objects(objects_tree, 4, 4, nullptr, 4, 4);
  if ( opt_5b_function_dump )
    dump_indexed_action_details(item_handle);
  return size_sum;
}
