#include "compiler_abi.h"
#include "object_uses.h"
#include "liveness_actions.h"

int adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item);

void refresh_moved_objects(SdsSourceFlowBlock *block, SdsSourceStatement *previous,
                           SdsSourceStatement *moved)
{
  adjust_ppnodes(previous, moved);
  find_obj_an(block, moved->action_or_context);
  lv_repair_action(moved);
  find_obj_an(block, previous->action_or_context);
  lv_repair_action(previous);
}
