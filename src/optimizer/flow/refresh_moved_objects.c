#include "compiler_abi.h"
#include "liveness_actions.h"

int adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item);
int find_obj_an(int block, int action);

void refresh_moved_objects(SdsSourceFlowBlock *block, SdsSourceStatement *previous,
                           SdsSourceStatement *moved)
{
  adjust_ppnodes(previous, moved);
  find_obj_an((int)block, (int)moved->action_or_context);
  lv_repair_action(moved);
  find_obj_an((int)block, (int)previous->action_or_context);
  lv_repair_action(previous);
}
