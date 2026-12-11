/* Inverse of ccm_bind_special_temporary (004842ba), from its code: "trkass:" under opt_37
   (stdout), the register's mask invalidated (backend_invalidate_register_mask), then
   track_register_expression (00484304) of the register and the expression; the value its.
   So the trace (the invalidation's record, the tracking's pre-order record) gives the
   register and the expression (inv_ccm_bind_special_temporary_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_bind[24] __asm__("DAT_004bc490");
int inv_ccm_bind_special_temporary_member(int special_register, unsigned int bound_expression, unsigned int value, const InvDriverCall *calls, int count)
{
  return special_register >= 0 && special_register < 24 && count == 2 && calls[0].kind == INV_DRIVER_INVALIDATE_MASK && calls[0].a == register_masks_bind[special_register]
         && calls[1].kind == INV_DRIVER_TRACK_EXPR && (int)calls[1].a == special_register && calls[1].b == bound_expression && calls[1].value == value;
}
