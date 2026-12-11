/* 00420dbc tree_has_opcode_32 (READ: tree_has_opcode(node, 32); its object carries the FLIRT label _iswcntrl (ccm1q_set_node_record calls it so)) */
#include "ccm1q_raw.h"
extern int __cdecl tree_has_opcode(SdsNodeCandidate *node, char) __asm__("FUN_00420cdd");
int __cdecl tree_has_opcode_32(ccm1q_node_candidate *node) __asm__("_iswcntrl");

int __cdecl tree_has_opcode_32(ccm1q_node_candidate *node)
{
  return tree_has_opcode((SdsNodeCandidate *)node, 32);
}
