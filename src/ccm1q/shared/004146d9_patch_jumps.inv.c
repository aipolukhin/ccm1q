/* Inverse of patch_jumps (004146d9), from its code: along the jump list (by word 0) each
   one's block (+4) given the target (set_jump_target); the value the last one's next,
   none (or the empty list's none).  So the trace is those calls in the list's order and
   the value none (inv_patch_jumps_member: 1, or 0); the calls' effects are
   set_jump_target's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_patch_jumps_member(const unsigned int *list, const unsigned int *target, const void *value, const InvDriverCall *calls, int count)
{
  int at = 0;
  for ( ; list; list = (const unsigned int *)list[0], ++at )
    if ( at >= count || calls[at].kind != INV_DRIVER_JUMP_TARGET || calls[at].a != list[1] || calls[at].b != (unsigned int)target )
      return 0;
  return at == count && !value;
}
