/* 00455323. Copy the expression node into a fresh slot and clear its occurrence or scratch word
 * at +0x18. */
/* IDA 00455323. The copied expression clears +0x18 after copying the entire node, as the allocator does for a
 * new node. */
#include "ccm1q_raw.h"
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source_node) __asm__("FUN_00455323");

SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source_node)
{
  SdsNodeCandidate *output; // [esp+Ch] [ebp-4h] BYREF

  node_allocate(&output);
  qmemcpy(output, source_node, sizeof(SdsNodeCandidate));
  output->unknown_18 = 0;
  return output;
}
