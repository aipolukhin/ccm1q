/* Inverse of refresh_moved_objects (0044440d), from its code: the pending nodes of the old
   item moved to the new one (adjust_ppnodes), the new item's action's objects found
   (find_obj_an) and its sets repaired (lv_repair_action), then the old item's the same;
   the value lv_repair_action's (no value: its register).  So the calls made are those
   five in order with those arguments (calls[]; their effects their own inverses'): 1, or
   0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_refresh_moved_objects(const unsigned char *block, const unsigned int *old_item, const unsigned int *new_item, const InvDriverCall *calls, int count)
{
  return count == 5 && calls[0].kind == INV_DRIVER_ADJUST && calls[0].a == (unsigned int)old_item && calls[0].b == (unsigned int)new_item
         && calls[1].kind == INV_DRIVER_OBJ_AN && calls[1].a == (unsigned int)block && calls[1].b == new_item[4]
         && calls[2].kind == INV_DRIVER_LV_ACTION && calls[2].a == (unsigned int)new_item
         && calls[3].kind == INV_DRIVER_OBJ_AN && calls[3].a == (unsigned int)block && calls[3].b == old_item[4]
         && calls[4].kind == INV_DRIVER_LV_ACTION && calls[4].a == (unsigned int)old_item;
}
