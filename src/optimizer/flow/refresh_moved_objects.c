#include "compiler_abi.h"
extern int __cdecl adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item);
extern int __cdecl find_obj_an(int, int);
extern unsigned int __cdecl lv_repair_action(int);
int __cdecl refresh_moved_objects(int action_block, int old_item, int *moved_item);

int __cdecl refresh_moved_objects(int action_block, int old_item, int *moved_item)
{
  adjust_ppnodes((SdsSourceStatement *)old_item, (SdsSourceStatement *)moved_item);
  find_obj_an(action_block, moved_item[4]);
  lv_repair_action(moved_item);
  find_obj_an(action_block, *(unsigned int *)(old_item + 16));
  return lv_repair_action(old_item);
}
