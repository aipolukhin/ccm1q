/* 00421e60 constant_condition (READ: a condition that is a plain constant (opcode 8, not a frame offset): its truth (constant_is_nonzero)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl constant_is_nonzero(int) __asm__("FUN_0048b53d");
int __cdecl constant_condition(int node_address, _BYTE *truth_value) __asm__("FUN_00421e60");

int __cdecl constant_condition(int node_address, _BYTE *truth_value)
{
  const SdsNodeCandidate *node = (const SdsNodeCandidate *)node_address;
  if ( node->opcode != 8 || (node->flags_candidate & 8) != 0 )
    return 0;
  *truth_value = constant_is_nonzero(node_address);
  return 1;
}
