/* Inverse of find_register_node_callback (00420a4b), from its code: a REG node (opcode 10)
   of the wanted register value becomes found_register_node; other nodes leave it.  So for
   a matching node the found node is that node and the one before any (2); for another
   node it was as it is (1); 0 when the state is not one the call leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *found_register_node_inverse __asm__("DAT_004b74d4");
extern int wanted_register_node_value_inverse __asm__("DAT_004b74dc");

int inv_find_register_node_callback(const InvNode *node)
{
  int match = node->opcode_0a == 10 && (int)node->left_1c == wanted_register_node_value_inverse;
  if ( match )
    return found_register_node_inverse == node ? 2 : 0;
  return 1;
}
