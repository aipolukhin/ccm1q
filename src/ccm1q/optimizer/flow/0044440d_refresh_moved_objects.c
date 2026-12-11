/* 0044440d refresh_moved_objects (READ: the pending nodes moved from an old item to a new one (adjust_ppnodes), both items' objects found again (find_obj_an) and their sets repaired (lv_repair_action)) */
#include "ccm1q_raw.h"
extern int __cdecl adjust_ppnodes(SdsSourceStatementCandidate *old_item, SdsSourceStatementCandidate *new_item) __asm__("FUN_0046a0c0");
extern int __cdecl find_obj_an(int, int) __asm__("FUN_004633fd");
extern _DWORD __cdecl lv_repair_action(int) __asm__("FUN_004571e9");
int __cdecl refresh_moved_objects(int action_block, int old_item, int *moved_item) __asm__("FUN_0044440d");

int __cdecl refresh_moved_objects(int action_block, int old_item, int *moved_item)
{
  adjust_ppnodes((SdsSourceStatementCandidate *)old_item, (SdsSourceStatementCandidate *)moved_item);
  find_obj_an(action_block, moved_item[4]);
  lv_repair_action(moved_item);
  find_obj_an(action_block, *(_DWORD *)(old_item + 16));
  return lv_repair_action(old_item);
}
