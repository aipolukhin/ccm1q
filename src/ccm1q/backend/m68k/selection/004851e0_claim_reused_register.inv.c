/* Inverse of claim_reused_register (004851e0), from its code: unless the registers are kept,
   a register not wholly taken (registers_taken against its mask) is got by tmpreg of a
   register rule (opcode 10, the register; not busy-special), and the node's tree registers
   released (ccm_release_tree_registers); then the node becomes the register (opcode 10,
   +0x1c the register), the value the register.  So the node after, the trace (tmpreg's
   pre-order record with the rule's bytes at its entry, the release's record) and
   registers_taken at entry give the arguments; the node's opcode and +0x1c before are
   overwritten: any (inv_claim_reused_register_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_claim[24] __asm__("DAT_004bc490");
int inv_claim_reused_register_member(const unsigned char *claimed_node, short claimed_register, int keep_registers, int value,
                                     unsigned int taken_before, const InvDriverCall *calls, int count)
{
  unsigned int mask;
  int k = 0;
  if ( claimed_node[10] != 10 || *(const int *)(claimed_node + 28) != claimed_register || value != claimed_register )
    return 0;
  if ( keep_registers )
    return count == 0;
  if ( claimed_register < 0 || claimed_register >= 24 )
    return 0;
  mask = register_masks_claim[claimed_register];
  if ( (taken_before & mask) != mask )
  {
    if ( count < 1 || calls[0].kind != INV_DRIVER_TMPREG || calls[0].b || calls[0].c != 10 || calls[0].d != (unsigned char)claimed_register )
      return 0;
    k = 1;
  }
  return count == k + 1 && calls[k].kind == INV_DRIVER_RELEASE_TREE && calls[k].a == (unsigned int)claimed_node;
}
