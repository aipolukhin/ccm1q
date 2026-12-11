/* Inverse of tree_has_opcode19 (00420d9e), from its code: tree_has_opcode of opcode 19.
   So the trees with (1) or without (0) a node of opcode 19 (inv_tree_has_opcode for 19). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_tree_has_opcode19(int value, int *opcode, int *present)
{
  *opcode = 19, *present = value != 0;
}
