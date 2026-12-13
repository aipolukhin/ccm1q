#include "compiler_abi.h"
extern int adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item);
extern int find_obj_an(int, int);
extern unsigned int lv_repair_action(int);
int refresh_moved_objects(int action_block, int old_item, int *moved_item)
{
  adjust_ppnodes((SdsSourceStatement *)old_item, (SdsSourceStatement *)moved_item);
  find_obj_an(action_block, moved_item[4]);
  lv_repair_action(moved_item);
  find_obj_an(action_block, *(unsigned int *)(old_item + 16));
  return lv_repair_action(old_item);
}
