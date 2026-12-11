/* Inverse of init_base_register_node (0047e6a0), from its code: init_operand_record of the
   base register node DAT_004bc750 with the register given, its value.  So the preimages
   are init_operand_record's with that record: the register the node's +0x1c now and the
   value (inv_init_base_register_node_holds: 1 when the node is so set and holds the value,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char base_register_node_init[32] __asm__("DAT_004bc750");
int inv_init_base_register_node_holds(int value)
{
  return inv_init_operand_record_holds(base_register_node_init, value);
}
